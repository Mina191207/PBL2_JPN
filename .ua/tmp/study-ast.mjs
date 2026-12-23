import { execFileSync } from 'node:child_process';
import { readFileSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { pathToFileURL } from 'node:url';

const [project, packagesPath] = process.argv.slice(2);
const modulePath = join(packagesPath, 'web-tree-sitter', 'web-tree-sitter.js');
const { Parser, Language } = await import(pathToFileURL(modulePath));
await Parser.init();
const parser = new Parser();
parser.setLanguage(await Language.load(join(packagesPath, 'tree-sitter-cpp', 'tree-sitter-cpp.wasm')));
const paths = execFileSync('git',
  ['ls-files', '-z', '--', '*.cpp', '*.h', '*.hpp', '*.tpp'], { cwd: project, encoding: 'utf8' })
  .split('\0').filter(Boolean);

const named = node => node?.childForFieldName('name');
const declarator = node => node?.childForFieldName('declarator');
const sourceText = node => node?.text.replace(/\s+/g, ' ').trim() ?? '';
const typeNodes = new Set(['class_specifier', 'struct_specifier', 'union_specifier', 'enum_specifier']);
const wrapperNodes = new Set(['pointer_declarator', 'reference_declarator', 'attributed_declarator']);
const sourceRange = node => [node.startPosition.row + 1, node.endPosition.row + 1];

function callable(node) {
  if (node?.type === 'function_declarator') return node;
  if (!wrapperNodes.has(node?.type)) return null;
  return node.namedChildren.map(callable).find(Boolean) ?? null;
}

function callableName(node) {
  if (node?.type === 'template_function' || node?.type === 'template_method')
    return callableName(named(node));
  if (node?.type === 'qualified_identifier') {
    const scope = sourceText(node.childForFieldName('scope'));
    const name = callableName(named(node));
    return name ? scope + '::' + name : '';
  }
  if (['identifier', 'field_identifier', 'destructor_name', 'operator_name', 'operator_cast'].includes(node?.type))
    return sourceText(node);
  return '';
}

function findCallSites(node) {
  return node.descendantsOfType('call_expression').map(site => {
    const target = site.childForFieldName('function');
    const field = target?.type === 'field_expression' ? target.childForFieldName('field') : target;
    return { expression: sourceText(target), name: callableName(field), line: site.startPosition.row + 1,
      argc: site.childForFieldName('arguments')?.namedChildren.filter(n => n.type !== 'comment').length ?? null };
  }).filter(call => call.expression);
}

function readVariant(text) {
  const parsed = parser.parse(text);
  const declarations = [];
  const errors = parsed.rootNode.descendantsOfType('ERROR')
    .map(node => ({ line: node.startPosition.row + 1, text: sourceText(node).slice(0, 130) }));
  const visit = (node, scope = [], enclosingType = '', insideFunction = false) => {
    if (node.type === 'namespace_definition') {
      const namespace = named(node)?.text;
      return node.namedChildren.forEach(child => visit(child, namespace ? [...scope, namespace] : scope, enclosingType, insideFunction));
    }
    if (typeNodes.has(node.type) && node.childForFieldName('body') && named(node)) {
      const name = named(node).text;
      const qualified = [...scope, name].join('::');
      const body = node.childForFieldName('body');
      const kind = node.type.replace('_specifier', '');
      declarations.push({ type: kind === 'enum' ? 'enum' : 'class', kind, name, qualified, owner: enclosingType,
        range: sourceRange(node), signature: text.slice(node.startIndex, body.startIndex).replace(/\s+/g, ' ').trim(),
        fields: kind === 'enum'
          ? body.namedChildren.filter(child => child.type === 'enumerator').map(child => named(child)?.text).filter(Boolean)
          : body.namedChildren.filter(child => child.type === 'field_declaration')
            .flatMap(child => child.childrenForFieldName('declarator').filter(item => !callable(item)).map(sourceText)),
        bases: node.namedChildren.find(child => child.type === 'base_class_clause')?.namedChildren
          .filter(child => ['type_identifier', 'qualified_identifier', 'template_type'].includes(child.type))
          .map(sourceText) ?? [] });
      body.namedChildren.forEach(child => visit(child, [...scope, name], qualified, insideFunction));
      return;
    }
    if (['alias_declaration', 'type_definition'].includes(node.type)) {
      const name = sourceText(named(node) ?? declarator(node));
      if (name) declarations.push({type:'alias', kind:'alias', name, qualified:[...scope,name].join('::'), owner:enclosingType,
        range:sourceRange(node), signature:sourceText(node)});
    }
    if (node.type === 'function_definition' || (!insideFunction && ['field_declaration', 'declaration'].includes(node.type))) {
      let found = false;
      for (const raw of node.childrenForFieldName('declarator')) {
        const fn = callable(raw);
        const declared = callableName(declarator(fn));
        if (!fn || !declared) continue;
        found = true;
        const definition = node.type === 'function_definition';
        const name = declared.split('::').at(-1);
        const owner = declared.includes('::') ? declared.slice(0, -(name.length + 2)) : enclosingType;
        const qualified = declared.includes('::') ? declared : [...scope, name].join('::');
        const body = node.childForFieldName('body');
        const parameterList = fn.childForFieldName('parameters')?.namedChildren.filter(item => item.type.includes('parameter_declaration')) ?? [];
        const isSpecial = node.namedChildren.some(child => ['default_method_clause','delete_method_clause'].includes(child.type));
        const signature = [sourceText(node.childForFieldName('type')), sourceText(raw)].filter(Boolean).join(' ');
        declarations.push({ type:'function', kind:definition ? 'definition' : 'declaration', name, qualified, owner,
          signature, range:sourceRange(node), column:fn.startPosition.column + 1,
          parameters:parameterList.map(sourceText),
          minArgs:parameterList.filter(item => item.type !== 'optional_parameter_declaration').length,
          maxArgs:parameterList.length,
          body: body && body.namedChildCount <= 2 ? sourceText(body).slice(0, 275) : '',
          calls: definition ? findCallSites(node) : [],
          special: isSpecial ? sourceText(node).split('=').at(-1).trim() : '' });
        if (body) body.namedChildren.forEach(child => visit(child, scope, enclosingType, true));
      }
      if (found) return;
    }
    if (node.type === 'init_declarator') {
      const value = node.childForFieldName('value');
      if (value?.type === 'lambda_expression') {
        const name = sourceText(declarator(node));
        const parent = node.parent;
        if (name) declarations.push({ type:'lambda', kind:'lambda', name, qualified:name, owner:enclosingType,
          signature:sourceText(value.childForFieldName('declarator')) || '[]', range:sourceRange(node),
          column:node.startPosition.column + 1, calls:findCallSites(value),
          within:parent?.startPosition.row + 1 });
      }
    }
    node.namedChildren.forEach(child => visit(child, scope, enclosingType, insideFunction));
  };
  visit(parsed.rootNode);
  parsed.delete();
  return { declarations, errors };
}

const result = {};
for (const path of paths) {
  const source = readFileSync(join(project, path), 'utf8');
  const pattern = /^(#ifdef _WIN32\r?\n)(int wmain[^\n]*\n)(#else\r?\n)(int main[^\n]*\n)(#endif\r?)(?=\n)/m;
  const split = pattern.test(source);
  const variants = split ? ['win','other'].map(platform => source.replace(pattern, (_m, _if, win, _else, other) =>
    '\n' + (platform === 'win' ? win : '\n') + '\n' + (platform === 'other' ? other : '\n'))) :
    [path === 'src/storage/FileStorage.cpp'
      ? source.replace(/^#ifdef _WIN32(\r?\n)(\s*\|\| \(GetFileAttributesW\([^\n]+\r?\n)#endif(\r?\n)/m, '$1$2$3')
      : source];
  const unique = new Map();
  const diagnostics = new Map();
  for (const variant of variants) {
    const { declarations, errors } = readVariant(variant);
    for (const item of declarations) unique.set(JSON.stringify([item.type,item.qualified,item.range,item.column]), item);
    for (const error of errors) diagnostics.set(JSON.stringify(error), error);
  }
  result[path] = { lines: source.split('\n').length - Number(source.endsWith('\n')),
    symbols: [...unique.values()].sort((a,b) => a.range[0]-b.range[0] || (a.column ?? 0)-(b.column ?? 0)),
    diagnostics: [...diagnostics.values()] };
}
writeFileSync(join(project, '.ua/tmp/study-ast.json'), JSON.stringify(result), 'utf8');
console.log(JSON.stringify({ files: Object.keys(result).length, kinds: Object.values(result).flatMap(f=>f.symbols)
  .reduce((counts, symbol) => ({...counts, [symbol.type]:(counts[symbol.type] ?? 0)+1}), {}),
  diagnostics: Object.entries(result).filter(([,data])=>data.diagnostics.length).map(([path,data])=>[path,data.diagnostics]) }));
