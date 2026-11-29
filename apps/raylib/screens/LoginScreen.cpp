#include "LoginScreen.h"
#include "../UITheme.h"
#include "../UiLayout.h"
#include "../Utf8.h"
#include <algorithm>

namespace {
void drawCover(const UiLayout::Login& ui, double openedAt) {
    const auto outer = ui.artwork;
    UITheme::drawPanel(outer, UITheme::card, 19);
    const Rectangle art{outer.x + 12, outer.y + 12, outer.width - 24, outer.height - 24};
    UITheme::beginClip(art);
    UITheme::drawArtwork(art, 0.65f, 0.52f, openedAt);
    EndScissorMode();
    UITheme::drawTape({art.x + 82, art.y + 2}, 108);

    const bool compact = art.width < 500;
    const float inset = compact ? 16.0f : 28.0f;
    const float captionHeight = compact ? 69.0f : 87.0f;
    const Rectangle caption{art.x + inset, art.y + art.height - captionHeight - inset,
                            std::min(art.width - inset * 2, 293.0f), captionHeight};
    UITheme::drawPanel(caption, UITheme::card, 14);
    const float divider = caption.x + caption.width - 62;
    for (float dy = 11; dy < caption.height - 9; dy += 6)
        DrawCircleV({divider, caption.y + dy}, 1.1f, UITheme::border);
    const int x = static_cast<int>(caption.x + 19);
    const int size = compact ? 36 : 46;
    const int y = static_cast<int>(caption.y + (caption.height - size) * 0.5f);
    UITheme::drawText(u8"桜", x, y, size, UITheme::roseInk);
    UITheme::drawText("Sakura", x + size + 12, y + (size - 20) / 2, 20, UITheme::plum);
    UITheme::drawBrandMark({divider + 30, caption.y + caption.height * 0.5f},
                          compact ? 24 : 32, UITheme::sakura);
}
}

LoginEvent LoginScreen::update(bool submitting) {
    using Event = LoginEvent::Type;
    if (submitting) return {};
    const UiLayout::Login ui;
    if (UiInput::tab()) {
        focus_.move({Username, Password, Visibility, Submit, Close});
        return {};
    }
    if (IsKeyPressed(KEY_ESCAPE) || focus_.activate(Close, ui.close)) return {Event::REQUEST_CLOSE};
    if (UiInput::click(ui.username)) focus_.id = Username;
    if (UiInput::click(ui.password)) focus_.id = Password;
    if (focus_.activate(Visibility, ui.visibility)) {
        passwordVisible_ = !passwordVisible_;
        if (!passwordVisible_) revealedFont_.clear();
        return {};
    }

    const bool inField = focus_.on(Username) || focus_.on(Password);
    UiInput::Edit edit;
    if (focus_.on(Username)) edit = UiInput::text(username_, usernameCursor_, 32, UiInput::username);
    if (focus_.on(Password)) edit = UiInput::password(password_, passwordCursor_);
    if (!focus_.activate(Submit, ui.submit) && !(inField && UiInput::enter()))
        return {edit.changed ? Event::EDITED : Event::NONE};
    if (password_.tooLong()) {
        clearPassword();
        focus_.id = Password;
        return {Event::PASSWORD_TOO_LONG};
    }
    if (username_.empty() || password().empty()) {
        focus_.id = username_.empty() ? Username : Password;
        return {Event::EMPTY_FIELDS};
    }
    passwordVisible_ = false;
    revealedFont_.clear();
    return {Event::SUBMIT};
}

void LoginScreen::draw(bool submitting, const std::string& message) const {
    const UiLayout::Login ui;
    ClearBackground(UITheme::background);
    UITheme::drawWashi({0, 0, ui.width, ui.height});
    if (artworkOpenedAt_ < 0) artworkOpenedAt_ = GetTime();
    UITheme::drawPanel({ui.panel.x, ui.panel.y, ui.panel.width - 13, ui.panel.height}, UITheme::card, 19);
    drawCover(ui, artworkOpenedAt_);
    const auto user = ui.username;
    const int x = static_cast<int>(user.x);
    const int brandY = static_cast<int>(ui.panel.y + 25);
    UITheme::drawPanel({user.x, static_cast<float>(brandY), 36, 36}, UITheme::rosePaper, 11, false);
    UITheme::drawBrandMark({user.x + 18, static_cast<float>(brandY + 18)}, 24, UITheme::roseInk);
    UITheme::drawText("PBL2 Japanese Learning", x + 47, brandY + 7, 17, UITheme::strongText);
    const int headingSize = ui.height < 640 ? 45 : 61;
    const int headingY = static_cast<int>(user.y - headingSize - 59);
    UITheme::drawText("Sign in", x, headingY, headingSize, UITheme::strongText);
    UITheme::drawText("Open your Japanese study notebook.", x, headingY + headingSize + 8, 17, UITheme::muted);
    UITheme::drawField(ui.username, "Username", username_, focus_.on(Username),
                       usernameCursor_.at(username_), "Enter username");
    const auto caret = passwordCursor_.at(password());
    if (passwordVisible_) {
        UITheme::drawField(ui.password, "Password", password(), focus_.on(Password),
                           caret, "Enter password", revealedFont_.prepare(password()));
    } else {
        const auto masked = password_.masked();
        const auto maskedCaret = Utf8::countValid(std::string_view(password()).substr(0, caret));
        UITheme::drawField(ui.password, "Password", masked, focus_.on(Password),
                           maskedCaret, "Enter password");
    }
    UITheme::drawButton(ui.visibility, passwordVisible_ ? "Hide" : "Show", false, true, false, focus_.on(Visibility));

    if (!message.empty()) {
        const float y = ui.password.y + ui.password.height + 10;
        const float height = std::min(UITheme::bannerHeight(user.width, message), ui.submit.y - y - 7);
        UITheme::drawStatusBanner({user.x, y, user.width, height}, message, true);
    }
    UITheme::drawButton(ui.submit, submitting ? "Signing in..." : "Sign in", true, !submitting, false, focus_.on(Submit));
    const int helpY = static_cast<int>(ui.submit.y + ui.submit.height + 14);
    UITheme::drawWrapped("For account or password help, contact your administrator.",
                         x, helpY, static_cast<int>(user.width), 15, UITheme::muted, 2);
    UITheme::drawButton(ui.close, "Close", false, true, false, focus_.on(Close));
}

void LoginScreen::clearPassword() noexcept {
    password_.clear();
    passwordCursor_.reset();
    revealedFont_.clear();
    passwordVisible_ = false;
}

void LoginScreen::reset() noexcept {
    clearPassword();
    std::fill(username_.begin(), username_.end(), '\0');
    username_.clear();
    usernameCursor_.reset();
    focus_.id = Username;
    artworkOpenedAt_ = -1.0;
}
