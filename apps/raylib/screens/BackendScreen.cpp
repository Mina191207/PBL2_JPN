#include "BackendScreen.h"
#include "../UITheme.h"
#include "../UiLayout.h"
#include "../Utf8.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace {
constexpr Color kBorder = UITheme::border;
constexpr Color kText = UITheme::text;
constexpr Color kMuted = UITheme::muted;
constexpr Color kHover = UITheme::hover;

constexpr float kActionButtonWidth = 170.0f;
struct BackendUiLayout {
    Rectangle content, list, refresh, banner, helper;
    float actionX, actionY;
};

bool isCollection(Section section) {
    return section == Section::Favorites || section == Section::History;
}

const char* sectionHelp(Section section) {
    switch (section) {
    case Section::Statistics: return "Review your resource totals and past quiz attempts.";
    case Section::Review: return "Review your saved favorites one card at a time.";
    case Section::Quiz: return "Choose a JLPT level with active questions to begin.";
    case Section::Packages: return "Choose a package folder, then export or import.";
    case Section::Accounts:
    case Section::Questions: return "Select a row, then choose View details to read the full record.";
    default: return "Select an entry to act on it.";
    }
}

BackendUiLayout layout(Section section, const std::string& message, UserRole role) {
    BackendUiLayout ui{};
    ui.content = UiLayout::content();
    const bool collection = isCollection(section);
    if (collection) ui.content.width = std::min(ui.content.width, 1160.0f);
    const float fullWidth = ui.content.width - 24.0f;
    const float left = ui.content.x + 12.0f;
    const float bottom = ui.content.y + ui.content.height;
    const bool stats = section == Section::Statistics;
    const bool quiz = section == Section::Quiz;
    const float bannerHeight = std::min(UITheme::bannerHeight(fullWidth, message), stats ? 100.0f : 120.0f);
    ui.banner = {left, bottom - bannerHeight - 8.0f, fullWidth, bannerHeight};
    const float usableBottom = bannerHeight > 0 ? ui.banner.y - 8.0f : bottom - 8.0f;
    ui.actionX = ui.content.x + ui.content.width - kActionButtonWidth - 14.0f;
    ui.actionY = ui.content.y + 72.0f;
    ui.refresh = {ui.actionX, ui.content.y + 8.0f, kActionButtonWidth, 32.0f};
    ui.helper = {left, ui.content.y + 44.0f, fullWidth, 20.0f};
    const float top = ui.content.y + (stats ? 152.0f : 72.0f);
    if (collection) {
        ui.actionX = left;
        ui.actionY = ui.refresh.y;
    } else if (quiz) {
        ui.actionX = left;
        ui.actionY = usableBottom - 40.0f;
    }
    const float listBottom = quiz ? ui.actionY - 8.0f :
        section == Section::Alphabet || collection ? usableBottom : std::min(usableBottom, bottom - 52.0f);
    const float sideSpace = section == Section::Accounts ? 208.0f : 220.0f;
    ui.list = {left, top, collection || stats || quiz || (section == Section::Alphabet && role == UserRole::LEARNER) ?
               fullWidth : ui.content.width - sideSpace,
               std::max(60.0f, listBottom - top)};
    return ui;
}

bool supportsRowDetails(Section section) {
    return section == Section::Accounts || section == Section::Questions || section == Section::Statistics;
}

Rectangle rowDetailsButton(Rectangle list) {
    return {list.x + 10.0f, list.y + list.height - 36.0f, UITheme::buttonWidth("View details") + 8.0f, 30.0f};
}

Rectangle rowDetailsDialog(Section section) {
    return section == Section::Statistics ? UiLayout::centeredDialog(500, 256)
                                          : UiLayout::centeredDialog(680, 500);
}
Rectangle rowDetailsViewport(Rectangle panel) {
    return {panel.x + 20.0f, panel.y + 62.0f, panel.width - 40.0f, panel.height - 126.0f};
}
Rectangle rowDetailsClose(Rectangle panel) {
    return {panel.x + panel.width - 122.0f, panel.y + panel.height - 52.0f, 102.0f, 36.0f};
}

std::vector<UITheme::WrappedText> rowDetails(const BackendTableData& table, const BackendId& selected,
                                             Rectangle viewport) {
    std::vector<UITheme::WrappedText> fields;
    const auto row = std::find_if(table.rows.begin(), table.rows.end(),
        [&](const auto& candidate) { return candidate.id == selected; });
    if (row != table.rows.end()) {
        for (std::size_t i = 0; i < table.headers.size() && i < row->cells.size(); ++i)
            fields.push_back(UITheme::wrap(table.headers[i] + ": " + row->cells[i], viewport.width - 20.0f, 18));
    }
    return fields;
}

float rowDetailsHeight(const std::vector<UITheme::WrappedText>& fields) {
    float height = 0.0f;
    for (const auto& field : fields) height += field.height() + 12.0f;
    return height;
}

Rectangle accountRoleFilterBounds(const BackendUiLayout& ui) {
    const float x = ui.list.x + 145.0f;
    return {x, ui.content.y + 6.0f, std::min(250.0f, ui.actionX - x - 10.0f), 32.0f};
}
std::vector<std::size_t> accountRows(const BackendTableData& table, std::size_t filter) {
    std::vector<std::size_t> rows;
    for (std::size_t i = 0; i < table.rows.size(); ++i) {
        const auto& row = table.rows[i];
        if (row.role == (filter == 1 ? UserRole::ADMIN : UserRole::LEARNER)) rows.push_back(i);
    }
    return rows;
}
Rectangle action(float x, float y, float w = kActionButtonWidth, float h = 40.0f) { return {x, y, w, h}; }

struct KanaCell {
    std::size_t source;
    Rectangle bounds;
};
struct KanaHeading {
    std::string label;
    float x, y, width;
};
struct KanaChart {
    Rectangle viewport;
    std::vector<KanaCell> cells;
    std::vector<KanaHeading> headings;
    float height;
};

Rectangle kanaTab(Rectangle list, bool katakana) {
    return {list.x + (katakana ? 120.0f : 0.0f), list.y - 58.0f, 112, 38};
}

std::string kanaGroup(const std::string& group) {
    if (group == "SMALL") return "Small kana";
    if (group == "HISTORICAL") return "Historical kana";
    if (group == "LOAN" || group == "VU") return "Loanword sounds";
    if (group == "LONG") return "Long vowel mark";
    if (group == "YOON") return "Additional combinations";
    return group;
}

KanaChart kanaChart(Rectangle viewport, const std::vector<AlphabetEntry>& entries, bool katakana) {
    // Empty positions belong to the chart geometry only.
    static constexpr std::array<std::u32string_view, 10> basic = {
        U"あいうえお", U"かきくけこ", U"さしすせそ", U"たちつてと", U"なにぬねの",
        U"はひふへほ", U"まみむめも", U"や ゆ よ", U"らりるれろ", U"わ を ん"
    };
    static constexpr std::array<std::u32string_view, 5> voiced = {
        U"がぎぐげご", U"ざじずぜぞ", U"だぢづでど", U"ばびぶべぼ", U"ぱぴぷぺぽ"
    };
    static constexpr auto combinations = U"きしちにひみりぎじびぴ";
    const Script script = katakana ? Script::KATAKANA : Script::HIRAGANA;
    std::unordered_map<std::string_view, std::size_t> byGlyph;
    for (std::size_t i = 0; i < entries.size(); ++i)
        if (entries[i].getScript() == script) byGlyph.try_emplace(entries[i].getGlyph(), i);
    std::vector<bool> placed(entries.size());
    KanaChart chart{viewport, {}, {}, 0};
    const bool wide = viewport.width >= 630;
    constexpr float blockGap = 36, gap = 5, headingHeight = 32;
    const float fitBasic = std::floor((viewport.height - headingHeight - gap * 9 - 4) / 10);
    const float preferred = wide ? std::clamp(fitBasic, 44.0f, 64.0f) : 64.0f;
    const float width = std::min(viewport.width - 18, wide ? (preferred + 6) * 10 + gap * 8 + blockGap : 370.0f);
    const float origin = std::floor(viewport.x + (viewport.width - width) * 0.5f);
    const float block = wide ? (width - blockGap) * 0.5f : width;
    const float cellWidth = std::min(64.0f, std::floor((block - gap * 4) / 5));
    const float cell = std::min(cellWidth, preferred);
    const float actualBlock = cellWidth * 5 + gap * 4;
    const float left = std::floor(origin + (block - actualBlock) * 0.5f);
    const float right = wide ? left + block + blockGap : left;
    const auto add = [&](std::size_t source, float x, float y, float w) {
        chart.cells.push_back({source, {std::floor(x), std::floor(y), std::floor(w), cell}});
        placed[source] = true;
    };
    const auto code = [&](char32_t hira) { return Utf8::encode(static_cast<int>(hira) + (katakana ? 0x60 : 0)); };
    const auto addGlyph = [&](const std::string& glyph, float x, float y, float w) {
        const auto found = byGlyph.find(glyph);
        if (found != byGlyph.end()) add(found->second, x, y, w);
    };
    const auto addTable = [&](const auto& rows, const char* label, float x, float y) {
        chart.headings.push_back({label, x, y, actualBlock});
        y += headingHeight;
        for (const auto row : rows) {
            for (std::size_t col = 0; col < row.size(); ++col)
                if (row[col] != U' ') addGlyph(code(row[col]), x + col * (cellWidth + gap), y, cellWidth);
            y += cell + gap;
        }
        return y;
    };
    const float firstBottom = addTable(basic, "Basic kana", left, 0);
    float y = addTable(voiced, "Voiced and semi-voiced kana", right, wide ? 0.0f : firstBottom + 20);
    y += 19;
    chart.headings.push_back({"Combined sounds", right, y, actualBlock});
    y += headingHeight;
    const float combinedWidth = (actualBlock - gap * 2) / 3;
    for (const char32_t prefix : std::u32string_view(combinations)) {
        constexpr std::u32string_view endings = U"ゃゅょ";
        for (std::size_t col = 0; col < endings.size(); ++col)
            addGlyph(code(prefix) + code(endings[col]), right + col * (combinedWidth + gap), y, combinedWidth);
        y += cell + gap;
    }
    y = std::max(firstBottom, y);
    std::vector<std::pair<std::string, std::vector<std::size_t>>> extras;
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (placed[i] || entries[i].getScript() != script) continue;
        std::string name = kanaGroup(entries[i].getGroupName());
        const auto group = std::find_if(extras.begin(), extras.end(), [&](const auto& item) { return item.first == name; });
        if (group == extras.end()) extras.push_back({std::move(name), {i}});
        else group->second.push_back(i);
    }
    const std::size_t columns = wide ? 9 : 4;
    const float extraWidth = (width - (columns - 1) * gap) / columns;
    for (const auto& group : extras) {
        y += 20;
        chart.headings.push_back({group.first, origin, y, width});
        y += headingHeight;
        for (std::size_t i = 0; i < group.second.size(); ++i)
            add(group.second[i], origin + (i % columns) * (extraWidth + gap), y + (i / columns) * (cell + gap), extraWidth);
        y += ((group.second.size() + columns - 1) / columns) * (cell + gap);
    }
    chart.height = y + 8;
    return chart;
}

Rectangle kanaOnScreen(Rectangle bounds, Rectangle viewport, float offset) {
    bounds.y += viewport.y - std::floor(offset);
    return bounds;
}

struct KanaDialog {
    Rectangle panel, previous, next, close, note;
};
KanaDialog kanaDialog() {
    const auto panel = UiLayout::centeredDialog(472, 386);
    const float x = panel.x + 24, y = panel.y + panel.height - 54;
    return {panel, {x, y, 92, 36}, {x + 100, y, 78, 36},
            {panel.x + panel.width - 106, y, 82, 36}, {x, panel.y + 224, panel.width - 48, panel.height - 294}};
}

float kanaMotion(double started) {
    if (!IsWindowReady() || !UITheme::motionEnabled() || started < 0) return 1.0f;
    return UITheme::easeOut(static_cast<float>((GetTime() - started) / 0.19));
}

void centeredKanaText(Rectangle bounds, const std::string& label, float y, int size, Color color) {
    const auto text = UITheme::ellipsize(label, bounds.width - 6, size);
    const float x = bounds.x + (bounds.width - UITheme::measureText(text.c_str(), size)) * 0.5f;
    UITheme::drawText(text.c_str(), static_cast<int>(x), static_cast<int>(y), size, color);
}

bool isTableSection(Section section) {
    return section == Section::Levels || section == Section::Accounts || section == Section::Questions ||
           section == Section::Favorites || section == Section::History || section == Section::Statistics;
}

using Event = BackendScreenEvent::Type;
struct TableAction { Event event; const char* label; float offset; bool needsTarget; bool primary = false; };

const std::initializer_list<TableAction>& tableActions(Section section, UserRole role) {
    static const std::initializer_list<TableAction> levels = {{Event::DELETE_ROW, "Delete level", 0, true},
        {Event::OPEN_CREATE, "Add level", 48, false, true}, {Event::EDIT_ROW, "Edit level", 96, true}};
    static const std::initializer_list<TableAction> accounts = {{Event::TOGGLE_ACCOUNT, "Toggle lock", 0, true},
        {Event::OPEN_CREATE, "Add account", 48, false, true}, {Event::EDIT_ROW, "Reset password", 96, true}};
    static const std::initializer_list<TableAction> alphabet = {{Event::DELETE_ROW, "Delete entry", 0, true},
        {Event::OPEN_CREATE, "Add entry", 48, false, true}, {Event::EDIT_ROW, "Edit entry", 96, true}};
    static const std::initializer_list<TableAction> questions = {{Event::TOGGLE_QUESTION, "Toggle question", 0, true},
        {Event::DELETE_ROW, "Delete question", 48, true}, {Event::OPEN_CREATE, "Add question", 96, false, true},
        {Event::EDIT_ROW, "Edit question", 144, true}};
    static const std::initializer_list<TableAction> favorites = {{Event::REMOVE_FAVORITE, "Remove favorite", 0, true}};
    static const std::initializer_list<TableAction> history = {{Event::REPLAY_HISTORY, "Search again", 0, true, true},
        {Event::REQUEST_CLEAR_HISTORY, "Clear history", 48, false}};
    static const std::initializer_list<TableAction> none{};
    switch (section) {
    case Section::Levels: return levels;
    case Section::Accounts: return accounts;
    case Section::Alphabet: return role == UserRole::ADMIN ? alphabet : none;
    case Section::Questions: return questions;
    case Section::Favorites: return favorites;
    case Section::History: return history;
    default: return none;
    }
}

Rectangle tableActionBounds(Section section, float x, float y, float offset) {
    if (!isCollection(section)) return action(x, y + offset);
    constexpr float width = 142;
    return action(x + (offset == 0 ? 0 : width + 8), y, width, 36);
}

struct BackendTableLayout {
    Rectangle clip;
    float columnsX;
    float rowHeight;
    std::size_t visibleRows;
    std::vector<float> widths;
};

BackendTableLayout tableLayout(const BackendUiLayout& ui, Section section, const BackendTableData& table) {
    BackendTableLayout result{};
    const float footer = supportsRowDetails(section) ? 44.0f : 24.0f;
    result.clip = {ui.list.x + 6.0f, ui.list.y + 42.0f, ui.list.width - 18.0f,
                   std::max(0.0f, ui.list.height - 42.0f - footer)};
    result.columnsX = ui.list.x + 12.0f;
    const float width = ui.list.width - 28.0f;
    result.rowHeight = section == Section::Favorites ? 64.0f : section == Section::History ? 54.0f : 42.0f;
    result.visibleRows = std::max<std::size_t>(1, static_cast<std::size_t>(result.clip.height / result.rowHeight));
    const auto column = [](const char* sample) { return UITheme::measureText(sample, 16) + 14.0f; };
    if (section == Section::Accounts && table.headers.size() == 4) {
        const float id = column("U00000"), role = column("Learner"), status = column("Locked");
        result.widths = {id, width - id - role - status, role, status};
    } else if (section == Section::Questions && table.headers.size() == 4) {
        const float id = column("Q00000"), level = column("JLPT N5"), status = column("Inactive");
        result.widths = {id, width - id - level - status, level, status};
    } else if (section == Section::Statistics && table.headers.size() == 3) {
        const float date = column("28 Nov 2026, 23:59");
        const float score = std::clamp(width * 0.23f, column("100 / 100"), 186.0f);
        result.widths = {score, width - score - date, date};
    } else if (section == Section::History && table.headers.size() == 2) {
        const float date = column("28 Nov 2026, 23:59");
        result.widths = {width - date, date};
    } else {
        std::vector<float> weights;
        if (section == Section::Levels) weights = {0.12f, 0.18f, 0.18f, 0.10f, 0.42f};
        else if (section == Section::Favorites) weights = {0.40f, 0.60f};
        if (weights.size() != table.headers.size() && !table.headers.empty())
            weights.assign(table.headers.size(), 1.0f / static_cast<float>(table.headers.size()));
        for (float weight : weights) result.widths.push_back(width * weight);
    }
    return result;
}

Rectangle tableRowBounds(const BackendTableLayout& ui, std::size_t visibleRow) {
    const float y = ui.clip.y + static_cast<float>(visibleRow) * ui.rowHeight;
    return {ui.clip.x, y, ui.clip.width, std::max(0.0f, std::min(ui.rowHeight - 2, ui.clip.y + ui.clip.height - y))};
}

Rectangle confirmDialog(bool package) {
    return package ? UiLayout::centeredDialog(700, 360, 20) : UiLayout::centeredDialog(460, 220, 20);
}
Rectangle confirmYes(Rectangle d) { return {d.x+d.width-236.0f,d.y+d.height-58.0f,104,38}; }
Rectangle confirmNo(Rectangle d) { return {d.x+d.width-120.0f,d.y+d.height-58.0f,96,38}; }

}

bool BackendScreen::click(Rectangle r) {
    return UiInput::click(r);
}
void BackendScreen::button(Rectangle r, const char* label, bool primary, bool enabled) {
    UITheme::drawButton(r,label,primary,enabled);
}
void BackendScreen::controlButton(int control, Rectangle r, const char* label, bool primary, bool enabled) const {
    UITheme::drawButton(r, label, primary, enabled, false, !modalOpen() && focus_.on(control));
}

bool BackendScreen::tab(Section section, UserRole role, const BackendTableData& table,
                        const std::vector<AlphabetEntry>& alphabet, const BackendActivityState& activity,
                        const std::string& message) {
    std::vector<int> order{Refresh};
    if (section == Section::Accounts) order.push_back(Roles);
    if (section == Section::Alphabet) {
        order.insert(order.end(), {Hiragana, Katakana});
        if (std::any_of(alphabet.begin(), alphabet.end(), [&](const AlphabetEntry& entry) {
            return entry.getScript() == (alphabetKatakana_ ? Script::KATAKANA : Script::HIRAGANA);
        })) order.push_back(Rows);
    }
    if (isTableSection(section) && !table.rows.empty() &&
        (section != Section::Accounts || accountRoleFilter_ == 0 || !accountRows(table, accountRoleFilter_).empty()))
        order.push_back(Rows);
    if (section == Section::Packages) {
        order.push_back(PackagePath);
        if (FolderField::nativeBrowse) order.push_back(PackageBrowse);
        order.insert(order.end(), {Export, Import});
    }
    if (supportsRowDetails(section) && hasSelection()) order.push_back(RowDetails);
    addStudyControls(order, section, activity);
    for (const auto& item : tableActions(section, role))
        if (!item.needsTarget || hasSelection()) order.push_back(actionControl(item.event));
    const bool moved = focus_.move(order, false);
    if (section == Section::Quiz && moved) revealQuizOption(layout(section, message, role).list, activity);
    return moved;
}

void BackendScreen::navigate(Section section) {
    if (section == section_) return;
    closeForm();
    confirmation_.reset();
    rowDetailsOpen_ = false;
    alphabetDetail_.reset();
    clearFocus();
    positions_[static_cast<std::size_t>(section_)] = {std::move(selected_), scrollOffset_};
    section_ = section;
    const auto& position = positions_[static_cast<std::size_t>(section)];
    selected_ = position.selected;
    scrollOffset_ = position.scroll;
}

void BackendScreen::revalidate(const BackendTableData& table, const std::vector<AlphabetEntry>& alphabet) {
    if (!hasSelection()) return;
    const auto present = section_ == Section::Alphabet
        ? std::any_of(alphabet.begin(), alphabet.end(), [&](const AlphabetEntry& entry) {
              return BackendId(entry.getId()) == selected_;
          })
        : std::any_of(table.rows.begin(), table.rows.end(), [&](const BackendTableRow& row) {
              return row.id == selected_ && (section_ != Section::Accounts || accountRoleFilter_ == 0 ||
                  row.role == (accountRoleFilter_ == 1 ? UserRole::ADMIN : UserRole::LEARNER));
          });
    if (!present) selected_ = {};
    if (alphabetDetail_ && std::none_of(alphabet.begin(), alphabet.end(), [&](const AlphabetEntry& entry) {
            return entry.getId() == *alphabetDetail_;
        })) alphabetDetail_.reset();
}

void BackendScreen::reset() noexcept {
    closeForm();
    positions_ = {};
    section_ = Section::Dashboard;
    selected_ = {};
    scrollOffset_ = quizQuestionIndex_ = accountRoleFilter_ = 0;
    alphabetScrollOffset_ = alphabetNoteOffset_ = 0;
    alphabetTabChanged_ = alphabetDetailOpened_ = -1;
    reviewDetailsScrollOffset_ = quizOffset_ = quizResultOffset_ = 0;
    reviewShowingAnswer_ = false;
    reviewTurnedAt_ = -1;
    alphabetKatakana_ = false;
    confirmation_.reset();
    rowDetailsOpen_ = false;
    alphabetDetail_.reset();
    clearFocus();
}

BackendScreenEvent BackendScreen::update(Section section, UserRole role, const std::vector<AlphabetEntry>& alphabet,
                                         const BackendTableData& table, const BackendActivityState& activity,
                                         const std::string& message) {
    const auto ui = layout(section, message, role);
    if (section == Section::Alphabet && alphabetDetail_) {
        updateAlphabet(ui.list, alphabet);
        return {};
    }
    if (rowDetailsOpen_) {
        const Rectangle panel = rowDetailsDialog(section);
        const Rectangle viewport = rowDetailsViewport(panel);
        if (IsKeyPressed(KEY_ESCAPE) || modalFocus_.activate(0, rowDetailsClose(panel))) rowDetailsOpen_ = false;
        else rowDetailsOffset_ = UiInput::scroll(viewport, rowDetailsHeight(rowDetails(table, selected_, viewport)),
                                                 rowDetailsOffset_, true);
        return {};
    }
    if (confirmation_) return updateConfirmation();
    if (formOpen_) {
        if (role == UserRole::ADMIN) return updateForm();
        closeForm();
    }
    const float bannerHeight = UITheme::bannerHeight(ui.banner.width, message);
    bannerOffset_ = bannerHeight > ui.banner.height
        ? UiInput::scroll(ui.banner, bannerHeight, bannerOffset_, false) : 0.0f;
    if (section == Section::Packages && role == UserRole::ADMIN) {
        const Rectangle path{ui.content.x+12,ui.content.y+100,ui.content.width-24,42};
        if (focus_.activate(Export, {path.x,path.y+52,kActionButtonWidth,38})) {
            BackendScreenEvent event(Event::EXPORT_PACKAGE);
            event.text = packageFolder_.path();
            return event;
        }
        if (focus_.activate(Import, {path.x+kActionButtonWidth+12,path.y+52,kActionButtonWidth,38})) {
            BackendScreenEvent event(Event::IMPORT_PACKAGE);
            event.text = packageFolder_.path();
            confirm(std::move(event), "Import this package?", "The package will be merged into current data.");
            return {};
        }
        if (packageFolder_.update(path, focus_, PackagePath, PackageBrowse))
            return {Event::EDITED};
    }
    if (focus_.activate(Refresh, ui.refresh)) return {Event::REFRESH};
    if (section == Section::Review) return updateReview(ui.list, ui.actionX, ui.actionY, activity);
    if (section == Section::Quiz) return updateQuiz(ui.list, ui.actionX, ui.actionY, activity);

    if (section == Section::Accounts && focus_.activate(Roles, accountRoleFilterBounds(ui))) {
        accountRoleFilter_ = (accountRoleFilter_+1)%3;
        scrollOffset_ = 0;
        revalidate(table, alphabet);
        return {};
    }
    if (isTableSection(section)) {
        if (supportsRowDetails(section) &&
            (focus_.activate(RowDetails, rowDetailsButton(ui.list), hasSelection()) ||
             (focus_.on(Rows) && hasSelection() && UiInput::confirm()))) {
            rowDetailsOpen_ = true;
            rowDetailsOffset_ = 0.0f;
            modalFocus_.id = 0;
            return {};
        }
        const bool filtered = section == Section::Accounts && accountRoleFilter_ != 0;
        const auto rows = filtered ? accountRows(table, accountRoleFilter_) : std::vector<std::size_t>{};
        const auto count = filtered ? rows.size() : table.rows.size();
        const auto bounds = tableLayout(ui, section, table);
        const auto idAt = [&](std::size_t i) -> const BackendId& { return table.rows[filtered ? rows[i] : i].id; };
        const auto maxOffset = count > bounds.visibleRows ? count - bounds.visibleRows : 0;
        scrollOffset_ = std::min(scrollOffset_, maxOffset);
        if (CheckCollisionPointRec(GetMousePosition(), ui.list)) {
            const float wheel = GetMouseWheelMove();
            if (wheel > 0 && scrollOffset_ > 0) --scrollOffset_;
            if (wheel < 0 && scrollOffset_ < maxOffset) ++scrollOffset_;
        }
        for (std::size_t i = 0; i < bounds.visibleRows && scrollOffset_ + i < count; ++i) {
            if (!click(tableRowBounds(bounds, i))) continue;
            focus_.id = Rows;
            selected_ = idAt(scrollOffset_ + i);
            return {};
        }
        if (focus_.on(Rows) && UiInput::rowKey()) {
            std::optional<std::size_t> current;
            if (hasSelection())
                for (std::size_t i = 0; i < count; ++i) if (idAt(i) == selected_) { current = i; break; }
            if (const auto next = UiInput::row(count, current)) {
                selected_ = idAt(*next);
                UiInput::revealRow(*next, bounds.visibleRows, scrollOffset_);
                return {};
            }
        }
    } else if (section == Section::Alphabet) {
        updateAlphabet(ui.list, alphabet);
        if (alphabetDetail_) return {};
    }
    return updateActions(section, role, ui.actionX, ui.actionY);
}

void BackendScreen::confirm(BackendScreenEvent event, std::string title, std::string message) {
    confirmation_ = Confirmation{std::move(event), std::move(title), std::move(message)};
    modalFocus_.id = 1;
}

BackendScreenEvent BackendScreen::updateConfirmation() {
    if (UiInput::tab()) { modalFocus_.move({0, 1}); return {}; }
    const auto dialog = confirmDialog(confirmation_->event.type == Event::REPLACE_PACKAGE);
    if (IsKeyPressed(KEY_ESCAPE) || modalFocus_.activate(1, confirmNo(dialog))) {
        confirmation_.reset();
        return {};
    }
    if (!modalFocus_.activate(0, confirmYes(dialog))) return {};
    auto event = std::move(confirmation_->event);
    confirmation_.reset();
    if (event.type == Event::DELETE_ROW) focus_.id = Rows;
    if (event.type == Event::SUBMIT_QUIZ) focus_.id = QuizText;
    return event;
}

BackendScreenEvent BackendScreen::updateActions(Section section, UserRole role, float x, float y) {
    for (const auto& item : tableActions(section, role)) {
        if (!focus_.activate(actionControl(item.event), tableActionBounds(section, x, y, item.offset),
                             !item.needsTarget || hasSelection())) continue;
        if (item.event == Event::OPEN_CREATE) { openCreateForm(section); return {}; }
        if (item.event == Event::DELETE_ROW) {
            confirm({Event::DELETE_ROW, selected_}, "Delete this record?", "This action cannot be undone.");
            return {};
        }
        return {item.event, item.needsTarget ? selected_ : BackendId{}};
    }
    return {};
}

void BackendScreen::drawStatisticsCards(Rectangle content, const BackendActivityState& activity) const {
    const char* labels[] = {"Vocabulary", "Grammar", "Kanji"};
    const std::size_t values[] = {activity.resourceStats ? activity.resourceStats->vocabulary : 0,
                                  activity.resourceStats ? activity.resourceStats->grammar : 0,
                                  activity.resourceStats ? activity.resourceStats->kanji : 0};
    const float gap = 12.0f;
    const float cardWidth = (content.width - 24.0f - gap * 2.0f) / 3.0f;
    for (std::size_t i = 0; i < 3; ++i) {
        const Rectangle card{content.x + 12.0f + static_cast<float>(i) * (cardWidth + gap),
                             content.y + 72.0f, cardWidth, 66.0f};
        UITheme::drawPanel(card, i == 1 ? UITheme::rosePaper : UITheme::parchment, 11, false);
        UITheme::drawText(labels[i], static_cast<int>(card.x + 16.0f), static_cast<int>(card.y + 9.0f), 15, kMuted);
        if (activity.resourceStats) {
            const std::string value = std::to_string(values[i]);
            UITheme::drawText(value.c_str(), static_cast<int>(card.x + 16.0f), static_cast<int>(card.y + 30.0f), 24, UITheme::strongText);
        } else {
            UITheme::drawText("—", static_cast<int>(card.x + 16.0f), static_cast<int>(card.y + 30.0f), 24, UITheme::strongText);
        }
    }

}

void BackendScreen::drawTablePage(Rectangle content, Rectangle list, Section section,
                                  const BackendTableData& table, const std::vector<std::size_t>* sourceRows,
                                  bool statisticsPage) const {
        BackendUiLayout ui{};
        ui.content = content;
        ui.list = list;
    const std::size_t rowCount = sourceRows ? sourceRows->size() : table.rows.size();
    UITheme::drawPanel(ui.list);
    const auto tableUi = tableLayout(ui, section, table);
    const float headerY = ui.list.y + 12.0f;
    UITheme::drawPanel({ui.list.x + 1, ui.list.y + 1, ui.list.width - 2, 35}, UITheme::parchment, 12, false);
    float columnX = tableUi.columnsX;
    for (std::size_t column = 0; column < table.headers.size(); ++column) {
        const auto label = UITheme::ellipsize(table.headers[column], tableUi.widths[column] - 8.0f, 16);
        UITheme::drawText(label.c_str(), static_cast<int>(columnX), static_cast<int>(headerY), 16, UITheme::strongText);
        columnX += tableUi.widths[column];
    }
    DrawLine(static_cast<int>(ui.list.x + 8.0f), static_cast<int>(ui.list.y + 36.0f),
             static_cast<int>(ui.list.x + ui.list.width - 14.0f), static_cast<int>(ui.list.y + 36.0f), kBorder);
    const std::size_t maxOffset = rowCount > tableUi.visibleRows ? rowCount - tableUi.visibleRows : 0;
    const std::size_t first = std::min(scrollOffset_, maxOffset);
    UITheme::beginClip(tableUi.clip);
    for (std::size_t visible = 0; visible < tableUi.visibleRows && first + visible < rowCount; ++visible) {
        const std::size_t source = first + visible;
        const auto& rowData = table.rows[sourceRows ? (*sourceRows)[source] : source];
        const Rectangle row = tableRowBounds(tableUi, visible);
        const bool selected = hasSelection() && rowData.id == selected_;
        const bool hovered = !modalOpen() && CheckCollisionPointRec(GetMousePosition(), row);
        if (selected || hovered)
            DrawRectangleRounded(row, 0.10f, 5, selected ? UITheme::selected :
                                 IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? UITheme::pressed : kHover);
        DrawLineEx({row.x, row.y + row.height}, {row.x + row.width, row.y + row.height}, 1, UITheme::rule);
        if (selected && !modalOpen() && focus_.on(Rows)) UITheme::drawFocus(row);
        const auto drawCell = [&](const std::string& value, float x, float width, int top, int size, Color color) {
            const auto label = UITheme::ellipsize(value, width - 8.0f, size);
            UITheme::drawText(label.c_str(), static_cast<int>(x), static_cast<int>(row.y + top), size, color);
        };
        float x = tableUi.columnsX;
        if (section == Section::Favorites && rowData.cells.size() == 4 && tableUi.widths.size() == 2) {
            const float wordWidth = tableUi.widths[0];
            const float meaningWidth = tableUi.widths[1];
            drawCell(rowData.cells[0], x, wordWidth, 6, 21, UITheme::strongText);
            drawCell(rowData.cells[2], x, wordWidth, 33, 14, kMuted);
            auto meaning = UITheme::wrap(rowData.cells[1], meaningWidth - 8, 16);
            if (meaning.lines.size() > 2) {
                meaning.lines.resize(2);
                meaning.lines.back() = UITheme::ellipsize(meaning.lines.back() + u8" …", meaningWidth - 8, 16);
            }
            meaning.draw(static_cast<int>(x + wordWidth), static_cast<int>(row.y + 7), kText);
            drawCell(rowData.cells[3], x + wordWidth, meaningWidth, 46, 13, kMuted);
            continue;
        }
        if (section == Section::History && rowData.cells.size() == 3 && tableUi.widths.size() == 2) {
            const bool filtered = !rowData.cells[2].empty();
            drawCell(rowData.cells[0], x, tableUi.widths[0], filtered ? 6 : 16, 18, UITheme::strongText);
            if (filtered) drawCell(rowData.cells[2], x, tableUi.widths[0], 28, 14, kMuted);
            drawCell(rowData.cells[1], x + tableUi.widths[0], tableUi.widths[1], 16, 16, kMuted);
            continue;
        }
        for (std::size_t column = 0; column < table.headers.size() && column < rowData.cells.size(); ++column) {
            const int size = statisticsPage && column == 0 ? 18 : 16;
            drawCell(rowData.cells[column], x, tableUi.widths[column], 10, size,
                     statisticsPage && column + 1 == table.headers.size() ? kMuted : kText);
            x += tableUi.widths[column];
        }
    }
    EndScissorMode();
    if (supportsRowDetails(section))
        controlButton(RowDetails, rowDetailsButton(ui.list), "View details", false, hasSelection());
    if (rowCount > tableUi.visibleRows) {
        const Rectangle track{ui.list.x + ui.list.width - 8.0f, tableUi.clip.y, 3.0f, tableUi.clip.height};
        DrawRectangleRounded(track,0.5f,3,UITheme::parchment);
        const float thumbHeight = std::max(22.0f, track.height * static_cast<float>(tableUi.visibleRows) / static_cast<float>(rowCount));
        const float offsetRatio = maxOffset > 0 ? static_cast<float>(first) / static_cast<float>(maxOffset) : 0.0f;
        DrawRectangleRounded({track.x,track.y+(track.height-thumbHeight)*offsetRatio,track.width,thumbHeight},0.5f,3,kBorder);
    }
    if (rowCount == 0) {
        const char* empty = statisticsPage ? "Submitted quizzes will appear here." :
            section == Section::Favorites ? "Save an entry from Search library to find it here." :
            section == Section::History ? "Searches you submit will appear here." : "No records are available.";
        UITheme::drawWrapped(empty, static_cast<int>(ui.list.x + 14.0f),
                             static_cast<int>(tableUi.clip.y + 12.0f), static_cast<int>(ui.list.width - 40.0f), 15, kMuted, 2);
    }

}

void BackendScreen::updateAlphabet(Rectangle list, const std::vector<AlphabetEntry>& entries) {
    const auto chart = kanaChart(list, entries, alphabetKatakana_);
    const auto find = [&](const BackendId& id) {
        return std::find_if(chart.cells.begin(), chart.cells.end(),
                            [&](const KanaCell& cell) { return BackendId(entries[cell.source].getId()) == id; });
    };
    const auto reveal = [&](const KanaCell& cell) {
        const auto b = cell.bounds;
        if (b.y < alphabetScrollOffset_) alphabetScrollOffset_ = b.y;
        else if (b.y + b.height > alphabetScrollOffset_ + list.height)
            alphabetScrollOffset_ = b.y + b.height - list.height;
    };
    if (alphabetDetail_) {
        const auto current = find(*alphabetDetail_);
        const auto dialog = kanaDialog();
        const bool hasPrevious = current != chart.cells.end() && current != chart.cells.begin();
        const bool hasNext = current != chart.cells.end() && std::next(current) != chart.cells.end();
        if (UiInput::tab()) {
            std::vector<int> order;
            if (hasPrevious) order.push_back(0);
            if (hasNext) order.push_back(1);
            order.push_back(2);
            modalFocus_.move(order);
        } else if (current == chart.cells.end() || IsKeyPressed(KEY_ESCAPE) || modalFocus_.activate(2, dialog.close)) {
            alphabetDetail_.reset();
            focus_.id = Rows;
            const auto origin = find(selected_);
            alphabetScrollOffset_ = std::min(alphabetScrollOffset_, std::max(0.0f, chart.height - list.height));
            if (origin != chart.cells.end() &&
                !CheckCollisionRecs(kanaOnScreen(origin->bounds, list, alphabetScrollOffset_), list)) reveal(*origin);
        } else if ((UiInput::key(KEY_LEFT) && hasPrevious) || modalFocus_.activate(0, dialog.previous, hasPrevious)) {
            alphabetDetail_ = entries[std::prev(current)->source].getId();
            alphabetNoteOffset_ = 0;
            if (std::prev(current) == chart.cells.begin() && modalFocus_.on(0)) modalFocus_.id = 2;
        } else if ((UiInput::key(KEY_RIGHT) && hasNext) || modalFocus_.activate(1, dialog.next, hasNext)) {
            alphabetDetail_ = entries[std::next(current)->source].getId();
            alphabetNoteOffset_ = 0;
            if (std::next(current, 2) == chart.cells.end() && modalFocus_.on(1)) modalFocus_.id = 2;
        } else {
            const auto note = UITheme::wrap(entries[current->source].getNote(), dialog.note.width - 12, 17);
            alphabetNoteOffset_ = UiInput::scroll(dialog.note, static_cast<float>(note.height()), alphabetNoteOffset_, true);
        }
        return;
    }
    if (focus_.activate(Hiragana, kanaTab(list, false)) || focus_.activate(Katakana, kanaTab(list, true))) {
        const bool katakana = focus_.on(Katakana);
        if (katakana != alphabetKatakana_) {
            alphabetKatakana_ = katakana;
            alphabetScrollOffset_ = 0;
            alphabetTabChanged_ = IsWindowReady() ? GetTime() : -1;
            selected_ = {};
        }
        return;
    }

    alphabetScrollOffset_ = UiInput::scroll(list, chart.height, alphabetScrollOffset_, false);
    const auto open = [&](const KanaCell& cell) {
        focus_.id = Rows;
        alphabetDetail_ = entries[cell.source].getId();
        selected_ = *alphabetDetail_;
        alphabetNoteOffset_ = 0;
        alphabetDetailOpened_ = IsWindowReady() ? GetTime() : -1;
        modalFocus_.id = 2;
    };
    if (click(list)) {
        for (const auto& cell : chart.cells) {
            if (!click(kanaOnScreen(cell.bounds, list, alphabetScrollOffset_))) continue;
            open(cell);
            return;
        }
    }
    if (!focus_.on(Rows) || chart.cells.empty()) return;
    const auto current = find(selected_);
    const auto firstVisible = std::find_if(chart.cells.begin(), chart.cells.end(), [&](const KanaCell& cell) {
        return cell.bounds.y >= alphabetScrollOffset_ &&
               cell.bounds.y + cell.bounds.height <= alphabetScrollOffset_ + list.height;
    });
    if (UiInput::confirm()) {
        const auto chosen = current != chart.cells.end() ? current :
            firstVisible != chart.cells.end() ? firstVisible : chart.cells.begin();
        reveal(*chosen);
        open(*chosen);
        return;
    }
    std::optional<std::size_t> index;
    if (current != chart.cells.end()) index = static_cast<std::size_t>(current - chart.cells.begin());
    auto next = UiInput::row(chart.cells.size(), index);
    if (UiInput::key(KEY_LEFT) && index && *index > 0) next = *index - 1;
    if (UiInput::key(KEY_RIGHT) && index && *index + 1 < chart.cells.size()) next = *index + 1;
    if (next) {
        const auto& cell = chart.cells[*next];
        selected_ = entries[cell.source].getId();
        reveal(cell);
    }
}

void BackendScreen::drawAlphabetPage(Rectangle list, const std::vector<AlphabetEntry>& entries) const {
    const auto chart = kanaChart(list, entries, alphabetKatakana_);
    const float offset = std::clamp(alphabetScrollOffset_, 0.0f, std::max(0.0f, chart.height - list.height));
    for (const bool katakana : {false, true}) {
        const auto tab = kanaTab(list, katakana);
        const bool active = katakana == alphabetKatakana_;
        const bool hovered = CheckCollisionPointRec(GetMousePosition(), tab) && !modalOpen();
        UITheme::drawPanel(tab, active ? UITheme::roseInk : hovered ? UITheme::hover : UITheme::card, 8, !active);
        centeredKanaText(tab, katakana ? "Katakana" : "Hiragana", tab.y + 8, 19, active ? UITheme::lightInk : kText);
        if (active) {
            const float width = (tab.width - 24) * kanaMotion(alphabetTabChanged_);
            DrawLineEx({tab.x + 12, tab.y + tab.height - 4}, {tab.x + 12 + width, tab.y + tab.height - 4}, 2,
                       UITheme::sakura);
        }
        if (!modalOpen() && focus_.on(katakana ? Katakana : Hiragana)) {
            if (active)
                DrawRectangleRoundedLinesEx({tab.x + 3, tab.y + 3, tab.width - 6, tab.height - 6}, 0.12f,
                                            5, 1, UITheme::lightInk);
            else UITheme::drawFocus(tab);
        }
    }
    DrawLineEx({list.x, list.y - 18}, {list.x + list.width, list.y - 18}, 1, UITheme::rule);
    if (chart.cells.empty()) {
        UITheme::drawText(alphabetKatakana_ ? "No Katakana entries." : "No Hiragana entries.",
                          static_cast<int>(list.x), static_cast<int>(list.y), 17, kMuted);
        return;
    }
    UITheme::drawPanel(list, UITheme::parchment, 14, false);
    UITheme::beginClip(list);
    for (const auto& heading : chart.headings) {
        const float y = list.y + heading.y - std::floor(offset);
        if (y + 27 < list.y || y > list.y + list.height) continue;
        UITheme::drawText(heading.label.c_str(), static_cast<int>(heading.x), static_cast<int>(y + 2), 18,
                          UITheme::strongText);
        DrawLineEx({heading.x, y + 26}, {heading.x + heading.width, y + 26}, 1, UITheme::border);
    }
    for (const auto& item : chart.cells) {
        const Rectangle cell = kanaOnScreen(item.bounds, list, offset);
        if (!CheckCollisionRecs(cell, list)) continue;
        const auto& entry = entries[item.source];
        const bool selected = BackendId(entry.getId()) == selected_;
        const bool hovered = !modalOpen() && CheckCollisionPointRec(GetMousePosition(), list) &&
                            CheckCollisionPointRec(GetMousePosition(), cell);
        const Color fill = selected ? UITheme::roseInk : !hovered ? UITheme::card :
            IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? UITheme::pressed : UITheme::hover;
        UITheme::drawPanel(cell, fill, 8, !selected);
        const int size = std::clamp(static_cast<int>(cell.height) - 15, 26, 36);
        centeredKanaText(cell, entry.getGlyph(), cell.y + 2, size, selected ? UITheme::lightInk : kText);
        centeredKanaText(cell, entry.getRomaji(), cell.y + cell.height - 18, 14,
                         selected ? UITheme::rosePaper : kMuted);
        if (selected && !modalOpen() && focus_.on(Rows))
            DrawRectangleRoundedLinesEx(cell, 0.27f, 8, 2, UITheme::sakura);
    }
    EndScissorMode();
    UITheme::drawScrollbar(list, chart.height, offset);
    if (!modalOpen() && focus_.on(Rows) && !hasSelection()) UITheme::drawFocus(list);

    if (!alphabetDetail_) return;
    const auto current = std::find_if(chart.cells.begin(), chart.cells.end(), [&](const KanaCell& cell) {
        return entries[cell.source].getId() == *alphabetDetail_;
    });
    if (current == chart.cells.end()) return;
    const auto& entry = entries[current->source];
    const auto dialog = kanaDialog();
    const auto panel = dialog.panel;
    const float progress = kanaMotion(alphabetDetailOpened_);
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(UITheme::scrim, 0.26f + progress * 0.37f));
    UITheme::drawDialog(panel);
    const Rectangle plate{panel.x + 10, panel.y + 10, panel.width - 20, 186};
    UITheme::drawPanel(plate, UITheme::roseInk, 12, false);
    const Vector2 center{plate.x + plate.width * 0.5f, plate.y + 84};
    DrawCircleLinesV(center, 55, Fade(UITheme::sakura, 0.15f + progress * 0.35f));
    DrawCircleLinesV(center, 61, Fade(UITheme::lightInk, 0.18f * progress));
    const auto note = UITheme::wrap(entry.getNote(), dialog.note.width - 12, 17);
    UITheme::drawText(alphabetKatakana_ ? "Katakana" : "Hiragana", static_cast<int>(panel.x + 24),
                      static_cast<int>(panel.y + 22), 16, UITheme::rosePaper);
    centeredKanaText(panel, entry.getGlyph(), panel.y + 48, 90, UITheme::lightInk);
    centeredKanaText(panel, entry.getRomaji(), panel.y + 151, 25, UITheme::sakura);
    DrawLineEx({dialog.note.x, dialog.note.y - 16}, {dialog.note.x + dialog.note.width, dialog.note.y - 16}, 1, UITheme::rule);
    UITheme::beginClip(dialog.note);
    note.draw(static_cast<int>(dialog.note.x), static_cast<int>(dialog.note.y - alphabetNoteOffset_), kText);
    EndScissorMode();
    UITheme::drawScrollbar(dialog.note, static_cast<float>(note.height()), alphabetNoteOffset_);
    UITheme::drawButton(dialog.previous, "Previous", false, current != chart.cells.begin(), false, modalFocus_.on(0));
    UITheme::drawButton(dialog.next, "Next", false, std::next(current) != chart.cells.end(), false, modalFocus_.on(1));
    UITheme::drawButton(dialog.close, "Close", true, true, false, modalFocus_.on(2));
}

void BackendScreen::drawActions(Rectangle content, Rectangle helper, float actionX, float actionY, Section section,
                                UserRole role, const std::string& message, bool messageError,
                                const BackendActivityState& activity) const {
    const float x=actionX,y=actionY;
    drawStudyActions(section, x, y, activity);
    for (const auto& item : tableActions(section, role))
        controlButton(actionControl(item.event), tableActionBounds(section, x, y, item.offset), item.label,
                      item.primary, !item.needsTarget || hasSelection());
    if (section == Section::Packages) {
        const Rectangle path{content.x+12,content.y+100,content.width-24,42};
        packageFolder_.draw(path, "Package folder", focus_, PackagePath, PackageBrowse, !modalOpen());
        controlButton(Export, {path.x,path.y+52,kActionButtonWidth,38},"Export package",true);
        controlButton(Import, {path.x+kActionButtonWidth+12,path.y+52,kActionButtonWidth,38},"Import package");
        UITheme::drawWrapped("Export creates the package folder. Import requires resource_levels.txt and the related resource files.",static_cast<int>(path.x),static_cast<int>(path.y+106),static_cast<int>(helper.width),14,kMuted);
    }
    if (formOpen_) drawForm(section, messageError ? message : std::string{});
    if (confirmation_) {
        const auto& dialog = *confirmation_;
        const auto type = dialog.event.type;
        const bool package = type == Event::REPLACE_PACKAGE;
        const Rectangle d = confirmDialog(package);
        DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),UITheme::scrim);
        UITheme::drawDialog(d);
        const int left = static_cast<int>(d.x + 24);
        const int width = static_cast<int>(d.width - 48);
        UITheme::drawText(dialog.title.c_str(), left, static_cast<int>(d.y + 24), 20, kText);
        if (package) {
            UITheme::drawWrapped("Destination: " + dialog.event.text, left, static_cast<int>(d.y + 64),
                                 width, 15, kText, 6);
        }
        UITheme::drawWrapped(dialog.message, left, static_cast<int>(d.y + (package ? 198 : 66)), width,
                             15, kMuted, package ? 4 : 3);
        const char* label = type == Event::IMPORT_PACKAGE ? "Import" :
                            type == Event::DELETE_ROW ? "Delete" : "Confirm";
        UITheme::drawButton(confirmYes(d), label, true, true, false, modalFocus_.on(0));
        UITheme::drawButton(confirmNo(d), "Cancel", false, true, false, modalFocus_.on(1));
    }
}

void BackendScreen::draw(Section section, UserRole role, const std::vector<AlphabetEntry>& entries,
                         const BackendTableData& table, const std::string& message,
                         bool messageError,
                         const BackendActivityState& activity) const {
    const bool statisticsPage = section == Section::Statistics;
    const BackendUiLayout ui = layout(section, message, role);
    controlButton(Refresh, ui.refresh, "Refresh");
    const bool tableView = isTableSection(section);
    const bool accountsTable = section == Section::Accounts;
    const bool filterAccounts = accountsTable && accountRoleFilter_ != 0;
    const auto sourceRows = filterAccounts ? accountRows(table, accountRoleFilter_) : std::vector<std::size_t>{};
    const bool alphabet = section == Section::Alphabet;
    const bool reviewPage = section == Section::Review;
    const bool quizPage = section == Section::Quiz;
    if (statisticsPage) drawStatisticsCards(ui.content, activity);
    if (!alphabet && !isCollection(section) && (!quizPage || !activity.quiz))
        UITheme::drawWrapped(sectionHelp(section), static_cast<int>(ui.helper.x), static_cast<int>(ui.helper.y),
                         static_cast<int>(ui.helper.width), 15, kMuted);
    if (accountsTable) {
        static const char* filters[] = {"All roles", "Admin", "Learner"};
        const std::string label = std::string("Role: ") + filters[accountRoleFilter_];
        controlButton(Roles, accountRoleFilterBounds(ui), label.c_str());
    }
    if (reviewPage) drawReviewPage(ui.list, activity, reviewDetailsScrollOffset_);
    else if (quizPage) drawQuizPage(ui.list, activity);
    else if (tableView) drawTablePage(ui.content, ui.list, section, table,
                                      filterAccounts ? &sourceRows : nullptr, statisticsPage);
    if (!alphabet && !modalOpen() && focus_.on(Rows) && !hasSelection()) UITheme::drawFocus(ui.list);
    if (!formOpen_ && (!reviewPage || reviewAnswerReady()))
        UITheme::drawStatusBanner(ui.banner, message, messageError, bannerOffset_);
    drawActions(ui.content, ui.helper, ui.actionX, ui.actionY, section, role, message, messageError, activity);
    if (alphabet && !alphabetDetail_) drawAlphabetPage(ui.list, entries);
    if (rowDetailsOpen_) drawRowDetails(table);
    if (alphabet && alphabetDetail_) drawAlphabetPage(ui.list, entries);
}

void BackendScreen::drawRowDetails(const BackendTableData& table) const {
    const Rectangle panel = rowDetailsDialog(section_);
    const Rectangle viewport = rowDetailsViewport(panel);
    const auto fields = rowDetails(table, selected_, viewport);
    const float height = rowDetailsHeight(fields);
    const float offset = std::min(rowDetailsOffset_, std::max(0.0f, height - viewport.height));
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), UITheme::scrim);
    UITheme::drawDialog(panel);
    const char* title = section_ == Section::Statistics ? "Quiz attempt" : "Record details";
    UITheme::drawText(title, static_cast<int>(viewport.x), static_cast<int>(panel.y + 24), 22, kText);
    UITheme::beginClip(viewport);
    float y = viewport.y - offset;
    for (const auto& field : fields) {
        field.draw(static_cast<int>(viewport.x + 4.0f), static_cast<int>(y), kText);
        y += field.height() + 12.0f;
    }
    EndScissorMode();
    UITheme::drawScrollbar(viewport, height, offset);
    UITheme::drawButton(rowDetailsClose(panel), "Close", true, true, false, modalFocus_.on(0));
}
