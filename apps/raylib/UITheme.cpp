#include "UITheme.h"

#include "UiText.h"
#include "Utf8.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#ifdef _WIN32
bool nativeClientAnimationEnabled();
#endif

namespace UITheme {
namespace {
constexpr int buttonSize = 17;
constexpr float buttonPadding = 8.0f;
constexpr int bannerSize = 16;
constexpr float bannerInsetX = 12.0f;
constexpr float bannerInsetY = 9.0f;
constexpr int fieldValueSize = 18;
constexpr float fieldInset = 10.0f;
Texture2D railway{};
bool animate = true;

float roundness(Rectangle bounds, float radius) {
    return std::clamp(radius * 2.0f / std::max(1.0f, std::min(bounds.width, bounds.height)), 0.0f, 1.0f);
}
}

bool loadArtwork() {
    if (!railway.id) {
        const std::string path = std::string(GetApplicationDirectory()) + "assets/art/sakura-railway.png";
        if (FileExists(path.c_str())) railway = LoadTexture(path.c_str());
        if (railway.id) SetTextureFilter(railway, TEXTURE_FILTER_BILINEAR);
    }
#ifdef _WIN32
    animate = nativeClientAnimationEnabled();
#else
    animate = true;
#endif
    if (const char* preference = std::getenv("PBL2_REDUCE_MOTION")) {
        const std::string_view reduced(preference);
        if (reduced == "0" || reduced == "1") animate = reduced == "0";
    }
    return railway.id != 0;
}

void unloadArtwork() {
    if (railway.id) UnloadTexture(railway);
    railway = {};
}

bool motionEnabled() { return animate; }

float easeOut(float progress) {
    const float remaining = 1.0f - std::clamp(progress, 0.0f, 1.0f);
    return 1.0f - remaining * remaining * remaining;
}

void drawArtwork(Rectangle bounds, float horizontalAnchor, float verticalAnchor, double openedAt) {
    if (bounds.width <= 0 || bounds.height <= 0) return;
    if (railway.id) {
        const float scale = std::max(bounds.width / railway.width, bounds.height / railway.height);
        const float cropWidth = bounds.width / scale;
        const float cropHeight = bounds.height / scale;
        DrawTexturePro(railway, {(railway.width - cropWidth) * horizontalAnchor,
                               (railway.height - cropHeight) * verticalAnchor, cropWidth, cropHeight},
                       bounds, {}, 0, WHITE);
    } else {
        DrawRectangleRec(bounds, plumRaised);
    }

    if (!animate || openedAt < 0) return;
    const float elapsed = static_cast<float>(GetTime() - openedAt) / 0.76f;
    if (elapsed >= 1.0f) return;
    const float remaining = 1.0f - easeOut(elapsed);
    const float fold = bounds.height * remaining;
    const float sweep = bounds.height * (0.28f + 0.53f * remaining);
    const Vector2 top{bounds.x, bounds.y};
    const Vector2 right{bounds.x + bounds.width, bounds.y};
    const Vector2 leftEdge{top.x, top.y + fold * 0.53f};
    const Vector2 rightEdge{right.x, top.y + fold * 0.53f + sweep * remaining};
    DrawTriangle(top, leftEdge, rightEdge, parchment);
    DrawTriangle(top, rightEdge, right, parchment);
    DrawLineEx(leftEdge, rightEdge, 2.0f, Fade(sakura, std::min(remaining * 3.0f, 0.85f)));
    for (int i = 0; i < 9; ++i) {
        const float offset = i * 0.087f;
        const float x = bounds.x + bounds.width * (0.09f + offset + elapsed * 0.036f);
        const float y = bounds.y + bounds.height * (0.09f + std::fmod(i * 0.287f, 0.53f) + elapsed * 0.24f);
        const float angle = static_cast<float>(i) * 0.81f + elapsed * 4;
        const Vector2 tip{std::cos(angle) * 5, std::sin(angle) * 5};
        DrawLineEx({x - tip.x, y - tip.y}, {x + tip.x, y + tip.y}, 4,
                   Fade(i % 2 == 0 ? sakura : rosePaper, std::sin(elapsed * PI) * 0.8f));
    }
}

void drawDarkButton(Rectangle bounds, const char* label, bool focused) {
    const bool hovered = CheckCollisionPointRec(GetMousePosition(), bounds);
    const bool down = hovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    const float shape = roundness(bounds, 9);
    DrawRectangleRounded(bounds, shape, 8, down ? plum : hovered ? plumHover : plumRaised);
    DrawRectangleRoundedLinesEx(bounds, shape, 8, focused ? 2.0f : 1.0f, focused ? sakura : plumRule);
    const auto lines = wrap(label, bounds.width - 10.0f, 15);
    const float firstY = bounds.y + (bounds.height - lines.height() + lines.lineHeight() - 15.0f) * 0.5f;
    for (std::size_t i = 0; i < lines.lines.size(); ++i) {
        const auto& line = lines.lines[i];
        drawText(line.c_str(), static_cast<int>(bounds.x + (bounds.width - measureText(line.c_str(), 15)) * 0.5f),
                 static_cast<int>(firstY + i * lines.lineHeight()), 15, lightInk);
    }
}

void drawPanel(Rectangle bounds, Color fill, float radius, bool outline) {
    const float shape = roundness(bounds, radius);
    DrawRectangleRounded(bounds, shape, 10, fill);
    if (outline) DrawRectangleRoundedLinesEx(bounds, shape, 10, 1.0f, rule);
}

void drawDialog(Rectangle bounds) {
    for (int spread = 12; spread > 0; spread -= 3) {
        const float inset = static_cast<float>(spread);
        drawPanel({bounds.x - inset, bounds.y + 7 - inset, bounds.width + inset * 2,
                   bounds.height + inset * 2}, Fade(plum, 0.10f), 16 + inset, false);
    }
    drawPanel(bounds, card, 16, false);
}

void drawBrandMark(Vector2 c, float size, Color color) {
    const float radius = size * 0.23f;
    for (int i = 0; i < 5; ++i) {
        const float angle = i * 2 * PI / 5 - PI * 0.5f;
        DrawCircleV({c.x + std::cos(angle) * radius, c.y + std::sin(angle) * radius}, radius * 0.82f, color);
    }
    DrawCircleV(c, radius * 0.29f, card);
}

void drawWashi(Rectangle bounds) {
    DrawRectangleRec(bounds, parchment);
    const Color dot = Fade(sakura, 0.25f);
    for (float y = bounds.y + 10; y < bounds.y + bounds.height - 2; y += 22) {
        for (float x = bounds.x + 10; x < bounds.x + bounds.width - 2; x += 22)
            DrawCircleV({x, y}, 1.1f, dot);
    }
}

void drawTape(Vector2 center, float width) {
    const Rectangle tape{center.x, center.y, width, 23};
    DrawRectanglePro(tape, {width * 0.5f, 11.5f}, -7, Fade(sakura, 0.84f));
    const Rectangle stripe{center.x, center.y + 6, width, 2};
    DrawRectanglePro(stripe, {width * 0.5f, 1}, -7, Fade(card, 0.38f));
}

void drawText(const char* value, int x, int y, int size, Color color) {
    if (value) UiText::draw(value, x, y, size, color);
}

int measureText(const char* value, int size) {
    return UiText::measure(value, size);
}

void drawFocus(Rectangle bounds) {
    DrawRectangleRoundedLinesEx(bounds, roundness(bounds, 9), 8, 2.0f, focus);
}

float buttonWidth(const char* label) {
    return measureText(label, buttonSize) + buttonPadding * 2.0f;
}

void drawButton(Rectangle bounds, const char* label, bool isPrimary, bool enabled,
                bool leftAligned, bool focused, bool isSelected) {
    const bool isHover = enabled && CheckCollisionPointRec(GetMousePosition(), bounds);
    const bool isPressed = isHover && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    const Color fill = !enabled ? disabled :
        isPrimary ? (isPressed ? primaryPressed : isHover ? primaryHover : primary) :
                    (isPressed ? pressed : isSelected ? selected : isHover ? hover : card);
    const float shape = roundness(bounds, 9);
    DrawRectangleRounded(bounds, shape, 8, fill);
    if (!isPrimary || !enabled)
        DrawRectangleRoundedLinesEx(bounds, shape, 8, 1.0f, !enabled ? rule : isSelected ? primary : border);
    const float available = bounds.width - buttonPadding * 2.0f;
    const auto labelText = wrap(label, available, buttonSize);
    const Color ink = !enabled ? muted : isPrimary ? card : isSelected ? primary : text;
    if (available > 0 && bounds.height >= buttonSize) {
        if (labelText.height() - labelText.lineHeight() + buttonSize <= bounds.height - 6.0f) {
            float y = bounds.y + (bounds.height - labelText.height() + labelText.lineHeight() - buttonSize) * 0.5f;
            for (const auto& line : labelText.lines) {
                const float x = leftAligned ? bounds.x + buttonPadding
                    : bounds.x + (bounds.width - measureText(line.c_str(), buttonSize)) * 0.5f;
                drawText(line.c_str(), static_cast<int>(x), static_cast<int>(y), buttonSize, ink);
                y += labelText.lineHeight();
            }
        } else {
            const auto shortened = ellipsize(label, available, buttonSize);
            const float x = leftAligned ? bounds.x + buttonPadding
                : bounds.x + (bounds.width - measureText(shortened.c_str(), buttonSize)) * 0.5f;
            drawText(shortened.c_str(), static_cast<int>(x),
                     static_cast<int>(bounds.y + (bounds.height - buttonSize) * 0.5f), buttonSize, ink);
        }
    }
    if (enabled && focused) drawFocus(bounds);
}

FieldView fieldView(std::string_view value, std::size_t cursor, float width, int size, const Font* privateFont) {
    const auto caret = Utf8::boundary(value, cursor);
    FieldView view{caret, caret, 0.0f};
    float right = 0.0f;
    // Leave context on both sides when editing in the middle of a long field.
    while (view.end < value.size() && right < width * 0.25f) {
        auto pos = view.end;
        const auto advance = UiText::glyphAdvance(Utf8::next(value, pos).codepoint, size, privateFont);
        if (right + advance > width * 0.25f) break;
        view.end = pos;
        right += advance;
    }
    while (view.begin > 0) {
        const auto prev = Utf8::previous(value, view.begin);
        auto pos = prev;
        const auto advance = UiText::glyphAdvance(Utf8::next(value, pos).codepoint, size, privateFont);
        if (view.caretX + advance > width - right) break;
        view.begin = prev;
        view.caretX += advance;
    }
    float used = view.caretX + right;
    while (view.end < value.size() && used < width) {
        auto pos = view.end;
        used += UiText::glyphAdvance(Utf8::next(value, pos).codepoint, size, privateFont);
        // Keep the glyph whole in the string. The viewport clips its pixels at the edge.
        view.end = pos;
    }
    return view;
}

std::size_t fieldCaretAt(Rectangle bounds, std::string_view value, std::size_t cursor, float mouseX) {
    const auto view = fieldView(value, cursor, std::max(0.0f, bounds.width - fieldInset * 2 - 2), fieldValueSize);
    float x = static_cast<float>(static_cast<int>(bounds.x + fieldInset));
    for (std::size_t pos = view.begin; pos < view.end;) {
        const auto start = pos;
        const float next = x + UiText::glyphAdvance(Utf8::next(value, pos).codepoint, fieldValueSize);
        if (mouseX < (std::round(x) + std::round(next)) * 0.5f) return start;
        x = next;
    }
    return view.end;
}

void drawField(Rectangle bounds, const std::string& label, std::string_view value, bool focused,
               std::size_t cursor, const char* placeholder, const Font* privateFont) {
    constexpr int valueSize = fieldValueSize;
    drawText(label.c_str(), static_cast<int>(bounds.x), static_cast<int>(bounds.y - 22), 15, muted);
    DrawRectangleRounded(bounds, roundness(bounds, 9), 8, card);
    if (!focused) DrawRectangleRoundedLinesEx(bounds, roundness(bounds, 9), 8, 1.0f, border);
    if (focused) drawFocus(bounds);
    const float available = std::max(0.0f, bounds.width - fieldInset * 2);
    const auto view = fieldView(value, cursor, std::max(0.0f, available - 2.0f), valueSize, privateFont);
    const int x = static_cast<int>(bounds.x + fieldInset);
    const int y = static_cast<int>(bounds.y + (bounds.height - valueSize) * 0.5f);
    BeginScissorMode(x, static_cast<int>(bounds.y + 4), static_cast<int>(available), static_cast<int>(bounds.height - 8));
    UiText::draw(value.empty() ? std::string_view(placeholder) : value.substr(view.begin, view.end - view.begin),
                 x, y, valueSize, value.empty() ? muted : text, privateFont);
    if (focused) DrawRectangle(x + static_cast<int>(std::round(view.caretX)), y, 1, valueSize, text);
    EndScissorMode();
}

int WrappedText::lineHeight() const { return fontSize + std::max(4, fontSize / 3); }
int WrappedText::height() const { return static_cast<int>(lines.size()) * lineHeight(); }

void WrappedText::draw(int x, int y, Color color, int maxLines) const {
    for (std::size_t i = 0; i < lines.size() && (maxLines <= 0 || i < static_cast<std::size_t>(maxLines)); ++i)
        drawText(lines[i].c_str(), x, y + static_cast<int>(i) * lineHeight(), fontSize, color);
}

WrappedText wrap(std::string_view value, float width, int fontSize) {
    WrappedText result{fontSize, {}};
    if (width <= 0 || value.empty()) return result;
    UiText::prepare(value, fontSize);
    const auto units = Utf8::decode(value);
    const auto space = [](int cp) { return cp == ' ' || cp == '\t' || cp == '\r'; };
    for (std::size_t start = 0; start < units.size();) {
        while (start < units.size() && space(units[start].codepoint)) ++start;
        if (start == units.size()) break;
        std::size_t end = start;
        std::size_t next = start;
        float used = 0;
        for (; end < units.size(); ++end) {
            const int cp = units[end].codepoint;
            if (cp == '\n') break;
            if (space(cp)) next = end + 1;
            used += UiText::glyphAdvance(cp, fontSize);
            if (used > width && end > start) break;
        }
        std::size_t lineEnd = end;
        if (end == units.size()) next = end;
        else if (units[end].codepoint == '\n') next = end + 1;
        else if (next > start) lineEnd = next - 1;
        else next = end;
        while (lineEnd > start && space(units[lineEnd - 1].codepoint)) --lineEnd;
        const auto beginByte = units[start].begin;
        const auto endByte = lineEnd > start ? units[lineEnd - 1].end : beginByte;
        result.lines.emplace_back(value.substr(beginByte, endByte - beginByte));
        start = next;
    }
    return result;
}

std::string ellipsize(std::string_view value, float width, int fontSize) {
    if (value.empty() || width <= 0) return {};
    UiText::prepare(value, fontSize);
    constexpr const char* ellipsis = "\xE2\x80\xA6";
    const float ellipsisWidth = measureText(ellipsis, fontSize);
    float used = 0;
    std::size_t end = 0;
    for (std::size_t next = 0; next < value.size();) {
        const int cp = Utf8::next(value, next).codepoint;
        if (cp == '\n') break;
        used += UiText::glyphAdvance(cp, fontSize);
        if (used > width) break;
        if (used + ellipsisWidth <= width) end = next;
        if (next == value.size()) return std::string(value);
    }
    return ellipsisWidth <= width ? std::string(value.substr(0, end)) + ellipsis : std::string{};
}

void drawWrapped(const std::string& value, int x, int y, int width, int fontSize,
                 Color color, int maxLines) {
    wrap(value, width, fontSize).draw(x, y, color, maxLines);
}

float bannerHeight(float width, const std::string& message) {
    return message.empty() ? 0.0f : wrap(message, width - bannerInsetX * 2, bannerSize).height() + bannerInsetY * 2;
}

void drawStatusBanner(Rectangle bounds, const std::string& message, bool isError, float offset) {
    if (message.empty() || bounds.height < bannerInsetY * 2) return;
    const Color fill = isError ? errorSurface : successSurface;
    const Color outline = isError ? error : success;
    const Color foreground = outline;
    DrawRectangleRounded(bounds, 0.18f, 6, fill);
    DrawRectangleRoundedLinesEx(bounds, 0.18f, 6, 1.0f, outline);
    const auto lines = wrap(message, bounds.width - bannerInsetX * 2, bannerSize);
    const Rectangle viewport{bounds.x + 4, bounds.y + bannerInsetY, bounds.width - 8, bounds.height - bannerInsetY * 2};
    offset = std::clamp(offset, 0.0f, std::max(0.0f, lines.height() - viewport.height));
    beginClip(viewport);
    lines.draw(static_cast<int>(bounds.x + bannerInsetX), static_cast<int>(viewport.y - offset), foreground);
    EndScissorMode();
    drawScrollbar(viewport, lines.height(), offset);
}

void beginClip(Rectangle viewport) {
    BeginScissorMode(static_cast<int>(viewport.x), static_cast<int>(viewport.y),
                     static_cast<int>(viewport.width), static_cast<int>(viewport.height));
}

void drawScrollbar(Rectangle viewport, float contentHeight, float offset) {
    if (contentHeight <= viewport.height) return;
    const Rectangle track{viewport.x + viewport.width - 4.0f, viewport.y, 3.0f, viewport.height};
    const float thumb = std::min(track.height, std::max(20.0f, track.height * viewport.height / contentHeight));
    DrawRectangleRounded(track, 0.5f, 3, parchment);
    DrawRectangleRounded({track.x, track.y + (track.height - thumb) * offset / (contentHeight - viewport.height),
                          track.width, thumb}, 0.5f, 3, border);
}
}
