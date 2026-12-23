import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import vm from 'node:vm';

const base = 'outputs/pbl2-understand/';
const page = readFileSync(base + 'tra-cuu.html','utf8');
const blob = page.match(/<script id="graph" type="application\/json">([\s\S]*?)<\/script>/)[1];
const script = page.match(/<script>\r?\n([\s\S]*?)<\/script>/)[1];
const graph = JSON.parse(blob);
assert.deepEqual(graph, JSON.parse(readFileSync(base + 'do-thi.json','utf8')));

class Element {
  constructor(tag) {
    this.tag = tag;
    this.children = [];
    this.handlers = {};
    this.attributes = {};
    this.value = '';
    this.textContent = '';
  }
  append(...items) { this.children.push(...items); }
  replaceChildren(...items) { this.children = items; }
  setAttribute(key,value) { this.attributes[key] = value; }
  addEventListener(key,listener) { this.handlers[key] = listener; }
  descendants() { return this.children.flatMap(child => [child,...child.descendants()]); }
}

const ids = Object.fromEntries(['graph','stats','tour','query','layer','kind','count','results','detail']
  .map(id => [id,new Element('div')]));
ids.graph.textContent = blob;
const document = { getElementById:id => ids[id], createElement:tag => new Element(tag) };
vm.runInNewContext(script,{document}, {filename:'tra-cuu.html'});
assert.equal(ids.detail.children[0].textContent,'main.cpp');
assert.equal(ids.tour.children.length,5);
assert.equal(ids.layer.children.length,8);
const mainJump = ids.detail.descendants().find(node => node.tag === 'button' && node.textContent === 'main');
mainJump.handlers.click();
assert.equal(ids.detail.children[0].textContent,'main');
const runJump = ids.detail.descendants().find(node => node.tag === 'button' && node.textContent === 'run');
runJump.handlers.click();
assert.equal(ids.detail.children[0].textContent,'run');
assert.ok(ids.detail.descendants().some(node => node.tag === 'button' && node.textContent === 'AppController::run'));
ids.query.value = 'KmpMatcher::findFirst';
ids.layer.value = 'search';
ids.kind.value = 'function';
ids.query.handlers.input();
assert.equal(ids.results.children.length,2);
const implementations = ids.results.children.filter(row =>
  row.descendants().some(item => item.textContent.startsWith('src/algorithms/KmpMatcher.cpp:')));
assert.equal(implementations.length,1);
implementations[0].children[0].handlers.click();
assert.equal(ids.detail.children[0].textContent,'KmpMatcher::findFirst');
assert.ok(ids.detail.descendants().some(node => node.href?.includes('KmpMatcher.cpp#L22')));
ids.query.value = 'NoSuchSymbolTest';
ids.query.handlers.input();
assert.equal(ids.results.children.length,0);
console.log('Smoke test passed: embedded data, entry point, call navigation, scoped search, source link and empty results.');
