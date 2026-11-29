#pragma once

#include "raylib.h"

#include <string>
#include <string_view>
#include <vector>

namespace UITheme {
inline constexpr Color background = {250, 245, 235, 255};
inline constexpr Color parchment = {255, 240, 245, 255};
inline constexpr Color card = {255, 253, 249, 255};
inline constexpr Color primary = {171, 53, 93, 255};
inline constexpr Color primaryHover = {150, 39, 72, 255};
inline constexpr Color primaryPressed = {126, 36, 67, 255};
inline constexpr Color border = {170, 118, 140, 255};
inline constexpr Color rule = {235, 202, 216, 255};
inline constexpr Color text = {74, 50, 61, 255};
inline constexpr Color strongText = {53, 33, 43, 255};
inline constexpr Color muted = {113, 81, 95, 255};
inline constexpr Color hover = {255, 240, 245, 255};
inline constexpr Color pressed = {247, 212, 225, 255};
inline constexpr Color selected = {252, 227, 236, 255};
inline constexpr Color focus = {165, 46, 84, 255};
inline constexpr Color disabled = {242, 234, 230, 255};
inline constexpr Color error = {150, 47, 77, 255};
inline constexpr Color errorSurface = {251, 229, 231, 255};
inline constexpr Color success = {63, 102, 76, 255};
inline constexpr Color successSurface = {233, 241, 229, 255};
inline constexpr Color scrim = {71, 43, 60, 155};
inline constexpr Color plum = {71, 43, 60, 255};
inline constexpr Color plumRaised = {99, 52, 71, 255};
inline constexpr Color plumHover = {120, 67, 90, 255};
inline constexpr Color plumRule = {144, 100, 120, 255};
inline constexpr Color lightInk = {255, 248, 242, 255};
inline constexpr Color roseMist = {243, 199, 215, 255};
inline constexpr Color sakura = {242, 132, 167, 255};
inline constexpr Color roseInk = {160, 47, 85, 255};
inline constexpr Color rosePaper = {252, 228, 236, 255};

bool loadArtwork();
void unloadArtwork();
bool motionEnabled();
float easeOut(float progress);
void drawArtwork(Rectangle bounds, float horizontalAnchor, float verticalAnchor = 0.5f, double openedAt = -1.0);
void drawDarkButton(Rectangle bounds, const char* label, bool focused);
void drawPanel(Rectangle bounds, Color fill = card, float radius = 14.0f, bool outline = true);
void drawDialog(Rectangle bounds);
void drawBrandMark(Vector2 center, float size, Color color);
void drawWashi(Rectangle bounds);
void drawTape(Vector2 center, float width);

void drawText(const char* value, int x, int y, int size, Color color);
int measureText(const char* value, int size);
void drawButton(Rectangle bounds, const char* label, bool primary = false,
                bool enabled = true, bool leftAligned = false, bool focused = false, bool isSelected = false);
void drawFocus(Rectangle bounds);
struct FieldView { std::size_t begin, end; float caretX; };
FieldView fieldView(std::string_view value, std::size_t cursor, float width, int size,
                    const Font* privateFont = nullptr);
std::size_t fieldCaretAt(Rectangle bounds, std::string_view value, std::size_t cursor, float mouseX);
void drawField(Rectangle bounds, const std::string& label, std::string_view value, bool focused = false,
               std::size_t cursor = std::string_view::npos, const char* placeholder = "",
               const Font* privateFont = nullptr);
void drawWrapped(const std::string& value, int x, int y, int width, int fontSize,
                 Color color, int maxLines = 0);
struct WrappedText {
    int fontSize;
    std::vector<std::string> lines;
    int lineHeight() const;
    int height() const;
    void draw(int x, int y, Color color, int maxLines = 0) const;
};
WrappedText wrap(std::string_view value, float width, int fontSize);
std::string ellipsize(std::string_view value, float width, int fontSize);
float buttonWidth(const char* label);
float bannerHeight(float width, const std::string& message);
void drawStatusBanner(Rectangle bounds, const std::string& message, bool isError, float offset = 0.0f);
void beginClip(Rectangle viewport);
void drawScrollbar(Rectangle viewport, float contentHeight, float offset);
}
