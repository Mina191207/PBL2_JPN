#pragma once

#include "raylib.h"

#include <algorithm>

namespace UiLayout {
inline float sidebarWidth() {
    return std::clamp(static_cast<float>(GetScreenWidth()) * 0.275f, 220.0f, 264.0f);
}

inline Rectangle content() {
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());
    const float left = std::min(width - 320.0f, sidebarWidth() + 36.0f);
    const float right = std::min(36.0f, std::max(16.0f, width * 0.025f));
    const float top = std::min(124.0f, std::max(104.0f, height * 0.172f));
    const float bottom = std::min(30.0f, std::max(16.0f, height * 0.045f));
    return {left, top, std::max(280.0f, width - left - right),
            std::max(220.0f, height - top - bottom)};
}

inline Rectangle centeredDialog(float preferredWidth, float preferredHeight, float margin = 24.0f) {
    const float width = std::min(preferredWidth, std::max(320.0f, static_cast<float>(GetScreenWidth()) - margin * 2.0f));
    const float height = std::min(preferredHeight, std::max(240.0f, static_cast<float>(GetScreenHeight()) - margin * 2.0f));
    return {(static_cast<float>(GetScreenWidth()) - width) * 0.5f,
            (static_cast<float>(GetScreenHeight()) - height) * 0.5f, width, height};
}

inline float margin() {
    return std::clamp(static_cast<float>(GetScreenWidth()) * 0.018f, 16.0f, 28.0f);
}

struct Login {
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());
    const float frame = std::clamp(width * 0.026f, 18.0f, 48.0f);
    const float panelWidth = std::clamp(width * 0.41f, 350.0f, 640.0f);
    const float formWidth = std::min(panelWidth - 92.0f, 415.0f);
    const Rectangle panel{frame, frame, panelWidth, height - frame * 2};
    const Rectangle artwork{panel.x + panel.width, frame, width - panelWidth - frame * 2, panel.height};
    const Rectangle username{panel.x + (panelWidth - formWidth) * 0.5f, height * 0.5f - 77.0f, formWidth, 46};
    const Rectangle password{username.x, username.y + 80, username.width - 78, 46};
    const Rectangle visibility{password.x + password.width + 8, password.y, 70, password.height};
    const Rectangle submit{username.x, username.y + 200, username.width, 50};
    const Rectangle close{width - frame - 104, frame + 16, 88, 38};
};
}
