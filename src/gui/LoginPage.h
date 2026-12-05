// LoginPage.h - Registration and Login screen (basic input validation, login / logout)
#pragma once
#include "Page.h"

namespace ft {

class LoginPage : public Page {
    HWND user_ = nullptr, pass_ = nullptr, msg_ = nullptr;

public:
    using Page::Page;
    const char* title() const override { return "Welcome"; }

    void create() override {
        HWND p = app.hwnd;
        add(ui::label(p, "Welcome to FitTrack", 300, 110, 420, 44, app.fontHeading));
        add(ui::label(p, "Log in, or create an account to build your fitness profile.", 300, 158, 460, 24,
                      app.fontNormal, theme::MUTED));
        add(ui::label(p, "Username", 300, 205, 200, 20, app.fontSmall, theme::MUTED));
        user_ = add(ui::edit(p, ID_LOGIN_USER, 300, 228, 400, 30, app.fontNormal));
        add(ui::label(p, "Password", 300, 275, 200, 20, app.fontSmall, theme::MUTED));
        pass_ = add(ui::edit(p, ID_LOGIN_PASS, 300, 298, 400, 30, app.fontNormal, true));
        add(ui::button(p, ID_LOGIN_BTN, "Log in", 300, 350, 190, 44, app.fontNormal, true));
        add(ui::button(p, ID_LOGIN_REG, "Create account", 510, 350, 190, 44, app.fontNormal, false));
        msg_ = add(ui::label(p, "", 300, 410, 420, 44, app.fontNormal, theme::DANGER));
    }

    void onEnter() override {
        SetWindowTextA(pass_, "");
        ui::setLabel(msg_, "", theme::DANGER);
    }

    bool onCommand(int id) override {
        if (id == ID_LOGIN_BTN || id == IDOK) { doLogin(); return true; }
        if (id == ID_LOGIN_REG) { doRegister(); return true; }
        return false;
    }

private:
    void enterSession(const std::string& name) {
        app.user = name;
        storage::loadProfile(name, app.profile, app.savedStep, app.profileComplete);
        app.history.clear();
        app.haveRec = false;
        app.returnToReview = false;
    }

    void doLogin() {
        std::string name = storage::normalizeUser(ui::text(user_));
        std::string pass = ui::text(pass_);
        if (name.empty() || pass.empty()) {
            ui::setLabel(msg_, "Please enter your username and password.", theme::DANGER);
            return;
        }
        if (!storage::authenticate(name, pass)) {
            ui::setLabel(msg_, "Wrong username or password.", theme::DANGER);
            return;
        }
        enterSession(name);
        app.goTo(PG_HOME);
    }

    void doRegister() {
        std::string name = storage::normalizeUser(ui::text(user_));
        std::string err;
        if (!storage::registerUser(name, ui::text(pass_), err)) {
            ui::setLabel(msg_, err, theme::DANGER);
            return;
        }
        enterSession(name);
        app.onboardStep = 0;
        app.goTo(PG_ONBOARD);  // new users go straight into the fitness assessment
    }
};

}  // namespace ft
