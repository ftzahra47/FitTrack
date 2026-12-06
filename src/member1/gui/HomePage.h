// HomePage.h - dashboard: stat cards, weekly schedule strip, progress ring, recent plans
#pragma once
#include <cstdio>
#include "Page.h"

namespace ft {

class HomePage : public Page {
    HWND startBtn_ = nullptr, planBtn_ = nullptr;
    std::vector<std::vector<std::string>> recent_;  // newest first: {timestamp, id, name, ...}

    static std::vector<std::string> split(const std::string& s) {
        std::vector<std::string> out;
        std::string cur;
        for (char c : s) { if (c == '|') { out.push_back(cur); cur.clear(); } else cur += c; }
        out.push_back(cur);
        return out;
    }

public:
    using Page::Page;

    void create() override {
        HWND p = app.hwnd;
        startBtn_ = add(ui::button(p, ID_HOME_START, "Start fitness assessment", layout::CX + 24, 574, 250, 46, app.fontBold, ui::BTN_PRIMARY));
        planBtn_ = add(ui::button(p, ID_HOME_PLAN, "View my plan", layout::CX + 290, 574, 190, 46, app.fontBold, ui::BTN_SECONDARY));
    }

    void onEnter() override {
        const char* btn = "Start fitness assessment";
        if (app.profileComplete) btn = "Update fitness profile";
        else if (app.savedStep > 0) btn = "Continue assessment";
        SetWindowTextA(startBtn_, btn);
        ShowWindow(planBtn_, app.profileComplete ? SW_SHOW : SW_HIDE);

        recent_.clear();
        std::vector<std::string> lines = storage::loadRecommendationHistory(app.user);
        for (size_t i = lines.size(); i-- > 0 && recent_.size() < 3;) recent_.push_back(split(lines[i]));
    }

    bool onCommand(int id) override {
        if (id == ID_HOME_START) { app.startAssessment(); return true; }
        if (id == ID_HOME_PLAN) { app.openPlan(); return true; }
        return false;
    }

    void onPaint(HDC dc, const RECT&) override {
        using namespace layout;
        const UserProfile& p = app.profile;
        bool done = app.profileComplete;

        ui::drawLine(dc, "Hi, " + app.user + "!", CX, 22, app.fontHeading, theme::TEXT);
        ui::drawLine(dc, done ? "Here is your fitness overview." : "Let's set up your fitness profile.", CX, 66, app.fontNormal, theme::MUTED);

        // ---- row 1: stat cards ----
        const char* caps[3] = {"GOAL", "LEVEL", "TRAINING AT"};
        std::string vals[3] = {done ? p.goal : "-", done ? p.experience : "-", done ? p.environment : "-"};
        for (int i = 0; i < 3; ++i) {
            RECT r = {CX + i * 299, 108, CX + i * 299 + 279, 200};
            if (i == 0) ui::fillRound(dc, r, 26, theme::LIME, theme::LIME);
            else ui::card(dc, r);
            ui::drawLine(dc, caps[i], r.left + 22, r.top + 16, app.fontSmall, i == 0 ? theme::HEADER : theme::MUTED);
            RECT v = {r.left + 22, r.top + 40, r.right - 16, r.bottom - 8};
            ui::drawText(dc, vals[i], v, app.fontTitle, theme::TEXT, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);
        }

        // ---- row 2: weekly schedule + progress ring ----
        RECT wk = {CX, 218, CX + 560, 404};
        ui::card(dc, wk);
        ui::drawLine(dc, "Weekly schedule", wk.left + 26, wk.top + 18, app.fontBold, theme::TEXT);
        static const char* letters[7] = {"M", "T", "W", "T", "F", "S", "S"};
        for (int i = 0; i < 7; ++i) {
            int cx = wk.left + 60 + i * 73, cy = wk.top + 88;
            bool on = done && p.days[i];
            ui::badge(dc, cx, cy, 25, on ? theme::LIME_DARK : theme::PALE, letters[i], app.fontBold, on ? theme::WHITE : theme::MUTED);
        }
        std::string sum = done ? (str(p.dayCount()) + " training day(s) per week  |  about " + str(p.sessionMinutes) + " min per session")
                               : "Finish the assessment to set up your week.";
        ui::drawLine(dc, sum, wk.left + 26, wk.top + 138, app.fontNormal, theme::MUTED);

        RECT rg = {CX + 580, 218, CX + 878, 404};
        ui::card(dc, rg);
        int pct = done ? 100 : (app.savedStep * 100) / 8;
        ui::ring(dc, rg.left + 88, rg.top + 93, 54, 14, pct / 100.0, theme::PALE, theme::LIME_DARK);
        RECT pc = {rg.left + 34, rg.top + 70, rg.left + 142, rg.top + 116};
        ui::drawText(dc, str(pct) + "%", pc, app.fontTitle, theme::TEXT, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        ui::drawLine(dc, "Assessment", rg.left + 168, rg.top + 66, app.fontBold, theme::TEXT);
        ui::drawLine(dc, done ? "complete" : "in progress", rg.left + 168, rg.top + 90, app.fontNormal, theme::MUTED);

        // ---- row 3: call to action + recent plans ----
        RECT cta = {CX, 422, CX + 560, 640};
        ui::fillRound(dc, cta, 26, theme::HEADER, theme::HEADER);
        int clip = ui::beginClip(dc, cta, 26);  // keep the decoration inside the card
        ui::circle(dc, cta.right - 30, cta.top + 20, 90, ui::mix(theme::HEADER, theme::LIME, 0.08), ui::mix(theme::HEADER, theme::LIME, 0.08));
        ui::endClip(dc, clip);
        ui::drawLine(dc, "YOUR FITNESS JOURNEY", cta.left + 26, cta.top + 24, app.fontSmall, theme::LIME);
        const char* head = done ? "Your plan is ready" : (app.savedStep > 0 ? "Finish your assessment" : "Let's build your plan");
        ui::drawLine(dc, head, cta.left + 26, cta.top + 52, app.fontHeading, theme::WHITE);
        RECT sub = {cta.left + 26, cta.top + 104, cta.right - 120, cta.top + 140};
        ui::drawWrapped(dc, done ? "Update your answers any time and we will find a new plan."
                                 : "Answer 8 quick questions and our decision tree picks a plan for you.",
                        sub, app.fontNormal, theme::SOFT_WHITE);

        RECT rc = {CX + 580, 422, CX + 878, 640};
        ui::card(dc, rc);
        ui::drawLine(dc, "Recent plans", rc.left + 24, rc.top + 18, app.fontBold, theme::TEXT);
        if (recent_.empty()) {
            ui::drawLine(dc, "No plans yet.", rc.left + 24, rc.top + 60, app.fontNormal, theme::MUTED);
        }
        for (size_t i = 0; i < recent_.size(); ++i) {
            int y = rc.top + 56 + (int)i * 52;
            const std::vector<std::string>& f = recent_[i];
            ui::badge(dc, rc.left + 38, y + 20, 16, i == 0 ? theme::LIME : theme::PALE, str((int)i + 1), app.fontSmall, theme::HEADER);
            RECT n = {rc.left + 66, y, rc.right - 14, y + 20};
            ui::drawText(dc, f.size() > 2 ? f[2] : "", n, app.fontBold, theme::TEXT, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
            ui::drawLine(dc, f.empty() ? "" : f[0], rc.left + 66, y + 22, app.fontCaption, theme::MUTED);
        }
    }
};

}  // namespace ft