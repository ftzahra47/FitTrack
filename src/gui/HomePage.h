// HomePage.h - dashboard after login
#pragma once
#include <cstdio>
#include "Page.h"

namespace ft {

class HomePage : public Page {
    HWND greeting_ = nullptr, sub_ = nullptr, startBtn_ = nullptr;

public:
    using Page::Page;
    const char* title() const override { return "Home"; }

    void create() override {
        HWND p = app.hwnd;
        greeting_ = add(ui::label(p, "", 60, 100, 800, 44, app.fontHeading));
        sub_ = add(ui::label(p, "", 60, 150, 800, 24, app.fontNormal, theme::MUTED));
        startBtn_ = add(ui::button(p, ID_HOME_START, "Start fitness assessment", 60, 230, 340, 52, app.fontBig, true));
        add(ui::button(p, ID_HOME_REC, "View my recommendation", 60, 300, 340, 52, app.fontBig, false));
        add(ui::button(p, ID_HOME_TREE, "Decision tree visualizer", 60, 370, 340, 52, app.fontBig, false));
        add(ui::button(p, ID_HOME_HIST, "Recommendation history", 60, 440, 340, 52, app.fontBig, false));
        add(ui::button(p, ID_HOME_LOGOUT, "Log out", 60, 530, 160, 44, app.fontNormal, false));
    }

    void onEnter() override {
        ui::setLabel(greeting_, "Hi, " + app.user + "!", theme::TEXT);
        std::string s;
        const char* btn = "Start fitness assessment";
        if (app.profileComplete) { s = "Your fitness profile is ready."; btn = "Update fitness profile"; }
        else if (app.savedStep > 0) { s = "You have an unfinished assessment - pick up where you left off."; btn = "Continue assessment"; }
        else s = "Answer a few questions and we will find a workout plan that fits you.";
        ui::setLabel(sub_, s, theme::MUTED);
        SetWindowTextA(startBtn_, btn);
    }

    void onPaint(HDC dc, const RECT&) override {
        struct Card { const char* title; std::string value; };
        const UserProfile& p = app.profile;
        Card cards[3] = {{"GOAL", app.profileComplete ? p.goal : "-"},
                         {"LEVEL", app.profileComplete ? p.experience : "-"},
                         {"TRAINING AT", app.profileComplete ? p.environment : "-"}};
        for (int i = 0; i < 3; ++i) {
            RECT r = {520 + i * 145, 230, 520 + i * 145 + 130, 360};
            ui::fillRound(dc, r, 22, i == 0 ? theme::LIME : theme::PALE, theme::BORDER);
            RECT t1 = {r.left + 14, r.top + 16, r.right - 8, r.top + 40};
            RECT t2 = {r.left + 14, r.top + 50, r.right - 8, r.bottom - 10};
            ui::drawText(dc, cards[i].title, t1, app.fontSmall, theme::MUTED, DT_LEFT | DT_SINGLELINE);
            ui::drawText(dc, cards[i].value, t2, app.fontBig, theme::TEXT, DT_LEFT | DT_WORDBREAK);
        }
        if (app.profileComplete) {
            RECT r = {520, 380, 940, 470};
            ui::fillRound(dc, r, 22, theme::WHITE, theme::BORDER);
            RECT t = {r.left + 18, r.top + 14, r.right - 14, r.bottom - 10};
            char buf[160];
            std::snprintf(buf, sizeof buf, "%d years  |  %.0f cm  |  %.0f kg\n%d training day(s) per week, ~%d min",
                          p.age, p.heightCm, p.weightKg, p.dayCount(), p.sessionMinutes);
            ui::drawText(dc, buf, t, app.fontNormal, theme::TEXT, DT_LEFT | DT_WORDBREAK);
        }
    }

    bool onCommand(int id) override {
        switch (id) {
        case ID_HOME_START:
            app.history.clear();
            app.returnToReview = false;
            app.onboardStep = app.profileComplete ? 0 : app.savedStep;
            app.goTo(PG_ONBOARD);
            return true;
        case ID_HOME_REC:
            if (!app.profileComplete) {
                MessageBoxA(app.hwnd, "Please complete the fitness assessment first.", "FitTrack", MB_OK | MB_ICONINFORMATION);
                return true;
            }
            app.makeRecommendation(false);
            app.goTo(PG_RESULT);
            return true;
        case ID_HOME_TREE:
            app.treeReturnPage = PG_HOME;
            app.goTo(PG_TREE);
            return true;
        case ID_HOME_HIST: showHistory(); return true;
        case ID_HOME_LOGOUT:
            app.user.clear();
            app.profile = UserProfile();
            app.haveRec = false;
            app.goTo(PG_LOGIN);
            return true;
        }
        return false;
    }

private:
    void showHistory() {
        std::vector<std::string> lines = storage::loadRecommendationHistory(app.user);
        if (lines.empty()) {
            MessageBoxA(app.hwnd, "No recommendations yet.", "FitTrack", MB_OK | MB_ICONINFORMATION);
            return;
        }
        std::string msg;
        size_t start = lines.size() > 10 ? lines.size() - 10 : 0;
        for (size_t i = lines.size(); i-- > start;) {  // newest first
            std::string l = lines[i];
            for (char& c : l) if (c == '|') c = '-';
            msg += l + "\n";
        }
        MessageBoxA(app.hwnd, msg.c_str(), "Recommendation history (newest first)", MB_OK);
    }
};

}  // namespace ft
