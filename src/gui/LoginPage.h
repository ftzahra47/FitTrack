// LoginPage.h - split-screen Registration / Login (basic input validation)
#pragma once
#include "Page.h"

namespace ft {

class LoginPage : public Page {
    HWND user_ = nullptr, pass_ = nullptr;
    std::string msg_;
    enum { FX = 660, FW = 440 };
    static RECT userFrame() { RECT r = {FX, 322, FX + FW, 374}; return r; }
    static RECT passFrame() { RECT r = {FX, 424, FX + FW, 476}; return r; }

public:
    using Page::Page;
    bool hasSidebar() const override { return false; }

    void create() override {
        HWND p = app.hwnd;
        user_ = add(ui::edit(p, ID_LOGIN_USER, FX + 18, 322 + 12, FW - 36, 28, app.fontInput));
        pass_ = add(ui::edit(p, ID_LOGIN_PASS, FX + 18, 424 + 12, FW - 36, 28, app.fontInput, true));
        add(ui::button(p, ID_LOGIN_BTN, "Log in", FX, 512, 210, 50, app.fontBold, ui::BTN_PRIMARY));
        add(ui::button(p, ID_LOGIN_REG, "Create account", FX + 230, 512, 210, 50, app.fontBold, ui::BTN_SECONDARY));
    }

    void onEnter() override {
        SetWindowTextA(pass_, "");
        msg_.clear();
    }

    bool onCommand(int id) override {
        if (id == ID_LOGIN_BTN || id == IDOK) { doLogin(); return true; }
        if (id == ID_LOGIN_REG) { doRegister(); return true; }
        return false;
    }

    void onPaint(HDC dc, const RECT&) override {
        // ---- left brand panel ----
        RECT left = {0, 0, 560, layout::H};
        ui::gradientV(dc, left, theme::HEADER, theme::HEADER_DARK);
        ui::circle(dc, 520, 90, 170, ui::mix(theme::HEADER, theme::LIME, 0.07), ui::mix(theme::HEADER, theme::LIME, 0.07));
        ui::circle(dc, 60, 640, 130, ui::mix(theme::HEADER_DARK, theme::LIME, 0.06), ui::mix(theme::HEADER_DARK, theme::LIME, 0.06));
        // clip the circles that spill into the right panel
        RECT right = {560, 0, layout::W, layout::H};
        ui::gradientV(dc, right, theme::BG_TOP, theme::BG_BOTTOM);

        RECT logo = {56, 56, 100, 100};
        ui::fillRound(dc, logo, 16, theme::LIME, theme::LIME);
        ui::drawText(dc, "F", logo, app.fontBig, theme::HEADER, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        ui::drawLine(dc, "FitTrack", 114, 60, app.fontTitle, theme::WHITE);

        ui::drawLine(dc, "Train smarter.", 56, 170, app.fontHuge, theme::WHITE);
        ui::drawLine(dc, "Get your plan.", 56, 226, app.fontHuge, theme::LIME);
        ui::drawLine(dc, "A fitness plan built around your goals,", 56, 296, app.fontNormal, theme::SOFT_WHITE);
        ui::drawLine(dc, "your schedule and your equipment.", 56, 320, app.fontNormal, theme::SOFT_WHITE);

        const char* feats[3] = {"8-step fitness assessment", "A plan matched to your answers",
                                "See exactly how the decision was made"};
        for (int i = 0; i < 3; ++i) {
            int y = 382 + i * 40;
            ui::badge(dc, 66, y + 11, 11, theme::LIME, "", app.fontSmall, theme::HEADER);
            ui::tick(dc, 66, y + 11, theme::HEADER);
            ui::drawLine(dc, feats[i], 92, y, app.fontNormal, theme::WHITE);
        }

        // dumbbell illustration
        COLORREF plate = theme::LIME, inner = ui::mix(theme::LIME, theme::HEADER, 0.35);
        RECT bar = {150, 596, 408, 606};
        ui::fillRound(dc, bar, 8, SOFT_BAR, SOFT_BAR);
        RECT p1 = {108, 556, 132, 646}, p2 = {132, 570, 152, 632}, p3 = {406, 570, 426, 632}, p4 = {426, 556, 450, 646};
        ui::fillRound(dc, p1, 12, plate, plate);
        ui::fillRound(dc, p2, 10, inner, inner);
        ui::fillRound(dc, p3, 10, inner, inner);
        ui::fillRound(dc, p4, 12, plate, plate);

        // ---- right: form ----
        ui::drawLine(dc, "Welcome back", FX, 176, app.fontHeading, theme::TEXT);
        ui::drawLine(dc, "Log in, or create an account to build your fitness profile.", FX, 226, app.fontNormal, theme::MUTED);
        ui::drawLine(dc, "Username", FX, 296, app.fontBold, theme::TEXT);
        ui::drawLine(dc, "Password", FX, 398, app.fontBold, theme::TEXT);
        drawFrame(dc, userFrame(), user_);
        drawFrame(dc, passFrame(), pass_);
        if (!msg_.empty()) {
            RECT m = {FX, 584, FX + FW, 640};
            ui::drawWrapped(dc, msg_, m, app.fontNormal, theme::DANGER);
        }
    }

private:
    enum { SOFT_BAR = RGB(205, 228, 205) };

    void drawFrame(HDC dc, RECT r, HWND edit) {
        bool focus = GetFocus() == edit;
        ui::fillRound(dc, r, 18, theme::WHITE, focus ? theme::LIME_DARK : theme::BORDER, focus ? 2 : 1);
    }

    void enterSession(const std::string& name) {
        app.user = name;
        storage::loadProfile(name, app.profile, app.savedStep, app.profileComplete);
        app.history.clear();
        app.haveRec = false;
        app.returnToReview = false;
    }

    void fail(const std::string& m) { msg_ = m; app.refresh(); }

    void doLogin() {
        std::string name = storage::normalizeUser(ui::text(user_));
        std::string pass = ui::text(pass_);
        if (name.empty() || pass.empty()) { fail("Please enter your username and password."); return; }
        if (!storage::authenticate(name, pass)) { fail("Wrong username or password."); return; }
        enterSession(name);
        app.goTo(PG_HOME);
    }

    void doRegister() {
        std::string name = storage::normalizeUser(ui::text(user_));
        std::string err;
        if (!storage::registerUser(name, ui::text(pass_), err)) { fail(err); return; }
        enterSession(name);
        app.onboardStep = 0;
        app.goTo(PG_ONBOARD);  // new users go straight into the fitness assessment
    }
};

}  // namespace ft