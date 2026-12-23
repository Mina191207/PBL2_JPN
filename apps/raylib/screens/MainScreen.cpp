#include "MainScreen.h"
#include "../UITheme.h"
#include "../UiLayout.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <unordered_set>
#include <utility>

namespace {
constexpr Color kBackground = UITheme::background;
constexpr Color kBorder = UITheme::rule;
constexpr Color kText = UITheme::text;
constexpr Color kMuted = UITheme::muted;

Rectangle sectionBounds(std::size_t index, std::size_t count) {
    const float top = std::clamp(static_cast<float>(GetScreenHeight()) * 0.19f, 132.0f, 146.0f);
    const float buttonHeight = std::clamp(static_cast<float>(GetScreenHeight()) * 0.058f, 30.0f, 42.0f);
    constexpr float preferredGap = 8.0f;
    const float bottom = static_cast<float>(GetScreenHeight()) - 126.0f;
    const float available = std::max(0.0f, bottom - top - 4.0f);
    const float gap = count > 1
                          ? std::max(0.0f, std::min(preferredGap,
                                (available - buttonHeight * static_cast<float>(count)) /
                                    static_cast<float>(count - 1)))
                          : 0.0f;
    const float step = buttonHeight + gap;
    const float side = UiLayout::sidebarWidth();
    return {14.0f, top + static_cast<float>(index) * step, side - 28.0f, buttonHeight};
}
Rectangle logoutBounds(UserRole role) {
    return {14.0f, static_cast<float>(GetScreenHeight()) - 64.0f,
            role == UserRole::LEARNER ? 72.0f : UiLayout::sidebarWidth() - 28.0f,
            role == UserRole::LEARNER ? 48.0f : 42.0f};
}
Rectangle changePasswordBounds() {
    return {94.0f, static_cast<float>(GetScreenHeight()) - 64.0f, UiLayout::sidebarWidth() - 108.0f, 48.0f};
}
Rectangle closeBounds() {
    return {static_cast<float>(GetScreenWidth() - 176), 28.0f, 144.0f, 46.0f};
}
void drawText(const char* text, float x, float y, float size, Color color) {
    UITheme::drawText(text, static_cast<int>(x), static_cast<int>(y), static_cast<int>(size), color);
}

void drawSectionIcon(Section section, Vector2 center, Color ink) {
    const auto line = [&](float x1, float y1, float x2, float y2) {
        DrawLineEx({center.x + x1, center.y + y1}, {center.x + x2, center.y + y2}, 1.6f, ink);
    };
    const auto box = [&](float x, float y, float w, float h) {
        DrawRectangleLinesEx({center.x + x, center.y + y, w, h}, 1.4f, ink);
    };
    switch (section) {
    case Section::Dashboard:
        box(-8, -8, 7, 7); box(2, -8, 7, 7); box(-8, 2, 7, 7); box(2, 2, 7, 7);
        break;
    case Section::Resources:
        DrawCircleLinesV({center.x - 2, center.y - 2}, 6, ink);
        line(3, 3, 9, 9);
        break;
    case Section::Favorites:
        line(-6, 8, -6, -8); line(-6, -8, 6, -8); line(6, -8, 6, 8);
        line(-6, 8, 0, 4); line(0, 4, 6, 8);
        break;
    case Section::History:
        DrawCircleLinesV(center, 8, ink);
        line(0, -5, 0, 0); line(0, 0, 4, 2);
        break;
    case Section::Review:
        box(-8, -5, 13, 12); line(-4, -8, 8, -8); line(8, -8, 8, 3);
        break;
    case Section::Quiz:
    case Section::Questions:
        box(-7, -8, 14, 16); line(-4, 0, -1, 3); line(-1, 3, 4, -3);
        break;
    case Section::Alphabet:
        line(-6, -8, -6, 8); line(-8, -5, 8, -5); line(-8, 5, 8, 5); line(6, -8, 6, 8);
        break;
    case Section::Statistics:
    case Section::Levels:
        line(-7, 8, -7, 2); line(0, 8, 0, -2); line(7, 8, 7, -7);
        line(-8, 9, 9, 9);
        break;
    case Section::Accounts:
        DrawCircleLinesV({center.x, center.y - 4}, 4, ink);
        line(-7, 8, -5, 3); line(-5, 3, 5, 3); line(5, 3, 7, 8);
        break;
    case Section::Packages:
        box(-8, -5, 16, 13); line(-8, -5, -4, -9); line(-4, -9, 4, -9);
        line(4, -9, 8, -5); line(-3, 0, 3, 0);
        break;
    case Section::Count:
        break;
    }
}

struct CalendarMonth { int year; int month; };

CalendarMonth currentUtcMonth(int offset) {
    const std::time_t now = std::time(nullptr);
    const std::tm* utc = std::gmtime(&now);
    int year = utc ? utc->tm_year + 1900 : 1970;
    int month = utc ? utc->tm_mon + 1 : 1;
    const int serial = year * 12 + month - 1 + offset;
    year = serial / 12;
    month = serial % 12 + 1;
    return {year, month};
}

int daysInMonth(int year, int month) {
    static constexpr int lengths[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) return 29;
    return lengths[month - 1];
}

int weekdaySundayFirst(int year, int month, int day) {
    year -= month <= 2;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yearOfEra = static_cast<unsigned>(year - era * 400);
    const unsigned adjustedMonth = month > 2 ? static_cast<unsigned>(month - 3) : static_cast<unsigned>(month + 9);
    const unsigned dayOfYear = (153 * adjustedMonth + 2) / 5 + static_cast<unsigned>(day) - 1;
    const unsigned dayOfEra = yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear;
    const int ordinal = era * 146097 + static_cast<int>(dayOfEra);
    return ((ordinal + 3) % 7 + 7) % 7;
}

Rectangle calendarPreviousButton(const Rectangle& panel) {
    return {panel.x + panel.width - 86.0f, panel.y + 18.0f, 32.0f, 32.0f};
}
Rectangle calendarNextButton(const Rectangle& panel) {
    return {panel.x + panel.width - 46.0f, panel.y + 18.0f, 32.0f, 32.0f};
}

int calendarWeeks(CalendarMonth month) {
    return (weekdaySundayFirst(month.year, month.month, 1) + daysInMonth(month.year, month.month) + 6) / 7;
}

struct DeskLayout {
    Rectangle cover;
    Rectangle calendar;
    Rectangle metrics;
    bool wide;
};

DeskLayout deskLayout(Rectangle content, CalendarMonth month, UserRole role) {
    const bool wide = content.width >= 820.0f && content.height >= 490.0f;
    const float gap = 22.0f;
    if (wide) {
        const float coverWidth = std::min(content.width * 0.57f, content.width - 346.0f);
        const float right = content.x + coverWidth + gap;
        const float rightWidth = content.width - coverWidth - gap;
        const float coverHeight = std::min(content.height, 620.0f);
        const float calendarHeight = std::clamp(132.0f + calendarWeeks(month) * 46.0f,
                                                300.0f, coverHeight - 90.0f);
        return {{content.x, content.y, coverWidth, coverHeight},
                {right, content.y, rightWidth, calendarHeight},
                {right, content.y + calendarHeight + 14, rightWidth, coverHeight - calendarHeight - 14}, true};
    }
    const float calendarWidth = std::min(730.0f, content.width);
    const float calendarHeight = std::max(210.0f, std::min(388.0f, content.height - 175.0f));
    return {{content.x, content.y, content.width, 84},
            {content.x, content.y + 104, calendarWidth, calendarHeight},
            {content.x, content.y + (role == UserRole::ADMIN ? 104.0f : 116.0f + calendarHeight),
             calendarWidth, role == UserRole::ADMIN ? content.height - 104.0f : 58.0f}, false};
}

Rectangle deskAction(const DeskLayout& desk, bool secondary) {
    const auto cover = desk.cover;
    const float inset = desk.wide ? 24.0f : 13.0f;
    const float y = desk.wide ? cover.y + cover.height - 64.0f : cover.y + 22.0f;
    const float x = desk.wide ? cover.x + inset : cover.x + cover.width - 256.0f;
    const float firstWidth = desk.wide ? 170.0f : 128.0f;
    return {x + (secondary ? firstWidth + 9.0f : 0.0f), y, secondary ? 106.0f : firstWidth, 42};
}

struct CalendarGrid {
    float x, y, width, cellWidth, cellHeight;
    int firstWeekday;
    Rectangle day(int date) const {
        const int index = firstWeekday + date - 1;
        return {x + index % 7 * cellWidth + 2, y + 22 + index / 7 * cellHeight,
                cellWidth - 4, std::max(16.0f, cellHeight - 3)};
    }
};

CalendarGrid calendarGrid(Rectangle panel, CalendarMonth month) {
    const float width = panel.width - 32;
    return {panel.x + 16, panel.y + 68, width, width / 7,
            std::clamp((panel.height - 133) / calendarWeeks(month), 18.0f, 65.0f),
            weekdaySundayFirst(month.year, month.month, 1)};
}

int currentUtcDay() {
    const std::time_t now = std::time(nullptr);
    const auto* utc = std::gmtime(&now);
    return utc ? utc->tm_mday : 1;
}

void drawMetricRow(Rectangle bounds, const char* label, const std::string& value, bool last) {
    const int fontSize = bounds.width < 145 ? 14 : 15;
    const int size = bounds.height < 30 ? 19 : 22;
    drawText(label, bounds.x + 12, bounds.y + (bounds.height - fontSize) * 0.5f, fontSize, kMuted);
    drawText(value.c_str(), bounds.x + bounds.width - 12 - UITheme::measureText(value.c_str(), size),
             bounds.y + (bounds.height - size) * 0.5f, size, UITheme::strongText);
    if (!last)
        DrawLineEx({bounds.x + 12, bounds.y + bounds.height},
                   {bounds.x + bounds.width - 12, bounds.y + bounds.height}, 1, UITheme::rule);
}

void drawCover(const DeskLayout& desk, bool admin, std::size_t due, bool searchFocus, bool studyFocus) {
    const Rectangle cover = desk.cover;
    const char* title = admin ? "Learning catalog" : "Open your notebook";
    UITheme::drawPanel(cover, UITheme::card, 16);
    if (desk.wide) {
        const Rectangle art{cover.x + 9, cover.y + 9, cover.width - 18, cover.height - 152};
        UITheme::drawArtwork(art, 0.56f, 0.46f);
        UITheme::drawTape({art.x + art.width - 76, art.y + 12}, 86);
        for (float x = art.x + 14; x < art.x + art.width - 8; x += 9)
            DrawCircleV({x, art.y + art.height + 5}, 1.35f, UITheme::sakura);
        drawText(title, cover.x + 24, cover.y + cover.height - 125, 33, UITheme::plum);
        UITheme::drawBrandMark({cover.x + cover.width - 35, cover.y + cover.height - 101},
                              25, UITheme::sakura);
    } else {
        const auto firstAction = deskAction(desk, false);
        const auto text = UITheme::ellipsize(title, firstAction.x - cover.x - 34, 24);
        drawText(text.c_str(), cover.x + 16, cover.y + 26, 24, UITheme::plum);
    }
    UITheme::drawButton(deskAction(desk, false), admin ? "Resources" : "Search library",
                        true, true, false, searchFocus);
    UITheme::drawButton(deskAction(desk, true), admin ? "Questions" : TextFormat("Review (%zu due)",due), false, true, false, studyFocus);
}

void drawDashboard(const AccountSummary& account, const DashboardData& dashboard,
                   const Rectangle& content, int monthOffset, bool previousFocused, bool nextFocused,
                   int focusedDay, bool searchFocus, bool studyFocus) {
    const bool admin = account.role == UserRole::ADMIN;
    const CalendarMonth month = currentUtcMonth(monthOffset);
    const DeskLayout desk = deskLayout(content, month, account.role);
    drawCover(desk, admin, dashboard.dueCount, searchFocus, studyFocus);
    if (!dashboard.loaded) {
        const std::string message = dashboard.message.empty() ? "Dashboard data could not be loaded." : dashboard.message;
        const auto panel = desk.calendar;
        UITheme::drawStatusBanner({panel.x, panel.y, panel.width, UITheme::bannerHeight(panel.width, message)}, message, true);
        return;
    }

    if (admin) {
        const std::size_t total = dashboard.resources.vocabulary + dashboard.resources.grammar + dashboard.resources.kanji;
        const std::array<std::pair<const char*, std::size_t>, 6> metrics = {{
            {"Total resources", total}, {"Vocabulary", dashboard.resources.vocabulary},
            {"Grammar", dashboard.resources.grammar}, {"Kanji", dashboard.resources.kanji},
            {"Accounts", dashboard.accountCount}, {"Questions", dashboard.questionCount}
        }};
        const Rectangle region = desk.wide ? desk.calendar : desk.metrics;
        const Rectangle ledger{region.x, region.y, region.width, std::min(region.height, 355.0f)};
        UITheme::drawPanel(ledger);
        drawText("Catalog overview", ledger.x + 20, ledger.y + 16, 24, UITheme::strongText);
        const float rowHeight = (ledger.height - 62.0f) / metrics.size();
        for (std::size_t i = 0; i < metrics.size(); ++i) {
            drawMetricRow({ledger.x + 8, ledger.y + 52 + i * rowHeight, ledger.width - 16, rowHeight},
                          metrics[i].first, std::to_string(metrics[i].second), i + 1 == metrics.size());
        }
        return;
    }

    const bool compact = !desk.wide;
    const Rectangle panel = desk.calendar;
    UITheme::drawPanel(panel);
    const std::array<std::pair<const char*, std::size_t>, 3> counts = {{
        {"Favorites", dashboard.favoriteCount}, {"Quizzes", dashboard.quizAttemptCount},
        {"Streak (UTC)", dashboard.learningStreak}
    }};
    const float column = (desk.metrics.width - 16) / counts.size();
    const float metricHeight = std::min(76.0f, desk.metrics.height);
    const std::string streakUnit = dashboard.learningStreak == 1 ? " day" : " days";
    UITheme::drawPanel({desk.metrics.x, desk.metrics.y, desk.metrics.width, metricHeight}, UITheme::rosePaper, 12, false);
    for (std::size_t i = 0; i < counts.size(); ++i) {
        const float valueX = desk.metrics.x + 13 + i * column;
        if (i > 0) DrawLineEx({valueX - 7, desk.metrics.y + 10},
                              {valueX - 7, desk.metrics.y + metricHeight - 10}, 1, UITheme::border);
        const auto number = std::to_string(counts[i].second) + (i == 2 ? streakUnit : "");
        const int valueSize = column < 105 ? 19 : 23;
        drawText(number.c_str(), valueX, desk.metrics.y + 7, valueSize, UITheme::roseInk);
        drawText(counts[i].first, valueX, desk.metrics.y + 10 + valueSize, 14, UITheme::text);
    }
    static constexpr const char* monthNames[] = {"January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"};
    const std::string monthLabel = std::string(monthNames[month.month - 1]) + " " + std::to_string(month.year);
    UITheme::drawText(monthLabel.c_str(), static_cast<int>(panel.x + 18.0f),
                      static_cast<int>(panel.y + 12.0f), 24, kText);
    drawText("Quiz activity (UTC)", panel.x + 18, panel.y + 42, 14, kMuted);
    UITheme::drawButton(calendarPreviousButton(panel), "<", false, true, false, previousFocused);
    UITheme::drawButton(calendarNextButton(panel), ">", false, monthOffset < 0, false, nextFocused);

    const auto grid = calendarGrid(panel, month);
    static constexpr const char* weekdays[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    for (int column = 0; column < 7; ++column)
        drawText(weekdays[column], grid.x + (column + 0.5f) * grid.cellWidth
                 - UITheme::measureText(weekdays[column], 14) * 0.5f, grid.y, 14, kMuted);
    DrawLineEx({grid.x, grid.y + 20}, {grid.x + grid.width, grid.y + 20}, 1, UITheme::rule);
    for (int week = 1; week < calendarWeeks(month); ++week) {
        const float y = grid.y + 20 + week * grid.cellHeight;
        DrawLineEx({grid.x, y}, {grid.x + grid.width, y}, 1, UITheme::rule);
    }

    std::unordered_set<std::string> activityDates(dashboard.quizActivityDatesUtc.begin(),
                                                   dashboard.quizActivityDatesUtc.end());
    const std::time_t now = std::time(nullptr);
    const std::tm* utc = std::gmtime(&now);
    const std::string today = utc ? TextFormat("%04d-%02d-%02d", utc->tm_year + 1900,
        utc->tm_mon + 1, utc->tm_mday) : "";
    for (int day = 1; day <= daysInMonth(month.year, month.month); ++day) {
        char date[11]{};
        std::snprintf(date, sizeof(date), "%04d-%02d-%02d", month.year, month.month, day);
        const bool active = activityDates.count(date) != 0;
        const bool isToday = today == date;
        const Rectangle cell = grid.day(day);
        const float marker = std::min(35.0f, cell.height);
        const Vector2 center{cell.x + cell.width * 0.5f, cell.y + cell.height * 0.5f};
        if (isToday) DrawCircleLinesV(center, marker * 0.48f, UITheme::primary);
        if (active) DrawCircleV({center.x + marker * 0.44f, center.y - marker * 0.28f}, 3, UITheme::primary);
        const std::string dayText = std::to_string(day);
        const int fontSize = compact ? 14 : 16;
        const int dayWidth = UITheme::measureText(dayText.c_str(), fontSize);
        UITheme::drawText(dayText.c_str(), static_cast<int>(cell.x + (cell.width - dayWidth) * 0.5f),
                          static_cast<int>(cell.y + (cell.height - fontSize) * 0.5f), fontSize, kText);
        if (day == focusedDay) UITheme::drawFocus(cell);
    }
    const bool hasCurrentMonthActivity = std::any_of(activityDates.begin(), activityDates.end(), [&](const std::string& date) {
        return date.size() >= 7 && date.substr(0, 4) == std::to_string(month.year) &&
               date.substr(5, 2) == (month.month < 10 ? "0" : "") + std::to_string(month.month);
    });
    UITheme::drawWrapped(hasCurrentMonthActivity ? "A dot marks a submitted quiz."
                                                  : "No quizzes submitted this month.",
                          static_cast<int>(panel.x + 18.0f), static_cast<int>(panel.y + panel.height - 30.0f),
                          static_cast<int>(panel.width - 36.0f), 14, kMuted, 2);
}
}

bool MainScreen::tab(UserRole role, Section section) {
    std::vector<int> order;
    for (std::size_t i = 0; i < menu(role).size(); ++i) order.push_back(static_cast<int>(i));
    order.push_back(SignOut);
    if (role == UserRole::LEARNER) order.push_back(ChangePassword);
    order.push_back(Close);
    if (section == Section::Dashboard) {
        order.push_back(DeskSearch);
        order.push_back(DeskStudy);
    }
    if (role == UserRole::LEARNER && section == Section::Dashboard) {
        order.push_back(PreviousMonth);
        if (calendarMonthOffset_ < 0) order.push_back(NextMonth);
        order.push_back(CalendarDays);
    }
    return focus_.move(order, false);
}

MainScreenEvent MainScreen::update(UserRole role, Section selectedSection) {
    if (focus_.activate(Close, closeBounds())) return {MainScreenEvent::Type::REQUEST_CLOSE};
    if (focus_.activate(SignOut, logoutBounds(role))) return {MainScreenEvent::Type::LOGOUT};
    if (role == UserRole::LEARNER && focus_.activate(ChangePassword, changePasswordBounds()))
        return {MainScreenEvent::Type::CHANGE_PASSWORD};
    if (selectedSection == Section::Dashboard) {
        const auto desk = deskLayout(UiLayout::content(), currentUtcMonth(calendarMonthOffset_), role);
        if (focus_.activate(DeskSearch, deskAction(desk, false)))
            return {MainScreenEvent::Type::SELECT_SECTION, Section::Resources};
        if (focus_.activate(DeskStudy, deskAction(desk, true)))
            return {MainScreenEvent::Type::SELECT_SECTION,
                    role == UserRole::ADMIN ? Section::Questions : Section::Review};
    }
    if (role == UserRole::LEARNER && selectedSection == Section::Dashboard) {
        const auto content = UiLayout::content();
        const Rectangle calendar = deskLayout(content, currentUtcMonth(calendarMonthOffset_), role).calendar;
        if (focus_.activate(PreviousMonth, calendarPreviousButton(calendar))) {
            --calendarMonthOffset_;
            calendarDay_ = 0;
        }
        else if (focus_.activate(NextMonth, calendarNextButton(calendar), calendarMonthOffset_ < 0)) {
            ++calendarMonthOffset_;
            calendarDay_ = 0;
            if (calendarMonthOffset_ == 0) focus_.id = PreviousMonth;
        }
        const auto month = currentUtcMonth(calendarMonthOffset_);
        const int count = daysInMonth(month.year, month.month);
        const auto grid = calendarGrid(deskLayout(content, month, role).calendar, month);
        if (UiInput::click(calendar)) {
            for (int day = 1; day <= count; ++day) {
                if (!UiInput::click(grid.day(day))) continue;
                focus_.id = CalendarDays;
                calendarDay_ = day;
                break;
            }
        }
        if (focus_.on(CalendarDays)) {
            const int current = calendarDay_ ? calendarDay_ : calendarMonthOffset_ == 0 ? currentUtcDay() : 1;
            const int step = UiInput::key(KEY_LEFT) ? -1 : UiInput::key(KEY_RIGHT) ? 1 :
                             UiInput::key(KEY_UP) ? -7 : UiInput::key(KEY_DOWN) ? 7 : 0;
            calendarDay_ = std::clamp(current + step, 1, count);
        }
    }
    const auto& items = menu(role);
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (focus_.activate(static_cast<int>(i), sectionBounds(i, items.size())))
            return {MainScreenEvent::Type::SELECT_SECTION, items.begin()[i].section};
    }
    return {};
}

void MainScreen::draw(const AccountSummary& account, Section selectedSection,
                      const DashboardData& dashboard, bool showFocus) const {
    const float sidebarWidth = UiLayout::sidebarWidth();
    ClearBackground(kBackground);
    UITheme::drawWashi({0, 0, sidebarWidth, static_cast<float>(GetScreenHeight())});
    DrawLineEx({sidebarWidth - 1, 0}, {sidebarWidth - 1, static_cast<float>(GetScreenHeight())}, 1, UITheme::rule);
    UITheme::drawPanel({22, 33, 44, 44}, UITheme::rosePaper, 12, true);
    UITheme::drawBrandMark({44, 55}, 26, UITheme::roseInk);
    drawText("Japanese Learning", 78, 37, 17, UITheme::strongText);
    drawText("PBL2", 78, 60, 14, UITheme::muted);
    DrawLine(22, 107, static_cast<int>(sidebarWidth) - 22, 107, UITheme::rule);

    const auto& items = menu(account.role);
    const auto first = sectionBounds(0, items.size());
    const auto last = sectionBounds(items.size() - 1, items.size());
    const float trackX = sidebarWidth - 29.0f;
    DrawLineEx({trackX, first.y + first.height * 0.5f},
               {trackX, last.y + last.height * 0.5f}, 1.4f, UITheme::sakura);
    for (std::size_t i = 0; i < items.size(); ++i) {
        const auto& entry = items.begin()[i];
        const Rectangle bounds = sectionBounds(i, items.size());
        const bool current = entry.section == selectedSection;
        const bool hovered = showFocus && CheckCollisionPointRec(GetMousePosition(), bounds);
        const bool pressed = hovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        const float centerY = bounds.y + bounds.height * 0.5f;
        if (current || hovered) {
            UITheme::drawPanel(bounds, pressed ? UITheme::pressed :
                               current ? UITheme::rosePaper : UITheme::card, 10, true);
        }
        const Color ink = current ? UITheme::roseInk : UITheme::strongText;
        drawSectionIcon(entry.section, {bounds.x + 20, centerY}, ink);
        drawText(entry.label, bounds.x + 40, centerY - 8, 17, ink);
        DrawCircleV({trackX, centerY}, 4, current ? UITheme::roseInk : UITheme::card);
        DrawCircleLinesV({trackX, centerY}, 4, current ? UITheme::roseInk : UITheme::sakura);
        if (showFocus && focus_.on(static_cast<int>(i))) UITheme::drawFocus(bounds);
    }

    DrawLine(16, GetScreenHeight() - 120, static_cast<int>(sidebarWidth) - 16,
             GetScreenHeight() - 120, UITheme::rule);
    BeginScissorMode(20, GetScreenHeight() - 116, static_cast<int>(sidebarWidth) - 40, 20);
    UITheme::drawText(account.username.c_str(), 20, GetScreenHeight() - 112, 16, UITheme::strongText);
    EndScissorMode();
    drawText(account.role == UserRole::ADMIN ? "Admin" : "Learner",
             20, GetScreenHeight() - 86, 14, UITheme::muted);
    const Rectangle logout = logoutBounds(account.role);
    UITheme::drawButton(logout, "Sign out", false, true, false, showFocus && focus_.on(SignOut));
    if (account.role == UserRole::LEARNER)
        UITheme::drawButton(changePasswordBounds(), "Change password", false, true, false, showFocus && focus_.on(ChangePassword));

    DrawRectangle(static_cast<int>(sidebarWidth), 0, GetScreenWidth() - static_cast<int>(sidebarWidth), 94,
                  UITheme::card);
    DrawLine(static_cast<int>(sidebarWidth), 94, GetScreenWidth(), 94, kBorder);
    const Rectangle content = UiLayout::content();
    const bool dashboardOpen = selectedSection == Section::Dashboard;
    const char* title = dashboardOpen ? (account.role == UserRole::ADMIN ? "Admin notebook" : "Study notebook")
                                      : sectionTitle(account.role, selectedSection);
    drawText(title, content.x, 22, 43, UITheme::strongText);
    UITheme::drawButton(closeBounds(), "Close", false, true, false, showFocus && focus_.on(Close));

    if (dashboardOpen)
        drawDashboard(account, dashboard, content, calendarMonthOffset_,
                      showFocus && focus_.on(PreviousMonth), showFocus && focus_.on(NextMonth),
                      showFocus && focus_.on(CalendarDays) ?
                          (calendarDay_ ? calendarDay_ : calendarMonthOffset_ == 0 ? currentUtcDay() : 1) : 0,
                      showFocus && focus_.on(DeskSearch), showFocus && focus_.on(DeskStudy));
}
