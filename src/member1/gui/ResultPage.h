// ResultPage.h - Workout Recommendation screen: hero, exercises, reason, decision path, notes
#pragma once
#include "Page.h"

namespace ft {

class ResultPage : public Page {
    std::string stamp_;

public:
    using Page::Page;

    void create() override {
        using namespace layout;
        HWND p = app.hwnd;
        add(ui::button(p, ID_RES_REGEN, "Regenerate plan", CX, 630, 190, 46, app.fontBold, ui::BTN_PRIMARY));
        add(ui::button(p, ID_RES_EDIT, "Edit my answers", CX + 202, 630, 190, 46, app.fontBold, ui::BTN_SECONDARY));
        add(ui::button(p, ID_RES_TREE, "View decision tree", CX + 404, 630, 210, 46, app.fontBold, ui::BTN_SECONDARY));
    }

    void onEnter() override { stamp_ = "Generated " + app.rec.timestamp; }

    bool onCommand(int id) override {
        switch (id) {
        case ID_RES_REGEN:  // re-runs the decision tree on the saved assessment state
            app.makeRecommendation(true);
            stamp_ = "Regenerated " + app.rec.timestamp;
            app.refresh();
            return true;
        case ID_RES_EDIT:
            app.returnToReview = false;
            app.onboardStep = 7;  // jump to the review step; the undo stack is kept
            app.goTo(PG_ONBOARD);
            return true;
        case ID_RES_TREE: app.openTree(); return true;
        }
        return false;
    }

    void onPaint(HDC dc, const RECT&) override {
        using namespace layout;
        const Recommendation& r = app.rec;

        // ---- hero ----
        RECT hero = {CX, 20, RIGHT, 150};
        ui::fillRound(dc, hero, 28, theme::HEADER, theme::HEADER);
        int clip = ui::beginClip(dc, hero, 28);  // keep the decoration inside the card
        ui::circle(dc, hero.right - 20, hero.top - 10, 100, ui::mix(theme::HEADER, theme::LIME, 0.07), ui::mix(theme::HEADER, theme::LIME, 0.07));
        ui::endClip(dc, clip);
        ui::drawLine(dc, "RECOMMENDED FOR YOU", hero.left + 28, hero.top + 16, app.fontSmall, theme::LIME);
        RECT nm = {hero.left + 28, hero.top + 38, hero.right - 280, hero.top + 78};
        ui::drawText(dc, r.plan.name, nm, app.fontHeading, theme::WHITE, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
        RECT ds = {hero.left + 28, hero.top + 82, hero.right - 280, hero.bottom - 10};
        ui::drawWrapped(dc, r.plan.description, ds, app.fontNormal, theme::SOFT_WHITE);
        ui::drawLine(dc, str(r.plan.sessionsPerWeek), hero.right - 240, hero.top + 30, app.fontHuge, theme::LIME);
        ui::drawLine(dc, "sessions / week", hero.right - 240, hero.top + 90, app.fontSmall, theme::SOFT_WHITE);
        ui::drawLine(dc, str(app.profile.sessionMinutes), hero.right - 110, hero.top + 30, app.fontHuge, theme::LIME);
        ui::drawLine(dc, "min / session", hero.right - 110, hero.top + 90, app.fontSmall, theme::SOFT_WHITE);

        // ---- exercises ----
        RECT ex = {CX, 164, CX + 430, 464};
        ui::card(dc, ex);
        ui::drawLine(dc, "Exercises", ex.left + 24, ex.top + 16, app.fontBold, theme::TEXT);
        size_t shown = r.plan.exercises.size() > 6 ? 6 : r.plan.exercises.size();
        for (size_t i = 0; i < shown; ++i) {
            int y = ex.top + 50 + (int)i * 40;
            ui::badge(dc, ex.left + 40, y + 16, 15, i == 0 ? theme::LIME : theme::PALE, str((int)i + 1), app.fontSmall, theme::HEADER);
            RECT t = {ex.left + 68, y + 4, ex.right - 16, y + 30};
            ui::drawText(dc, r.plan.exercises[i], t, app.fontNormal, theme::TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }

        // ---- why ----
        int x2 = CX + 450, w2 = CW - 450;
        RECT why = {x2, 164, x2 + w2, 288};
        ui::card(dc, why);
        ui::drawLine(dc, "Why this plan", why.left + 24, why.top + 14, app.fontBold, theme::TEXT);
        RECT wt = {why.left + 24, why.top + 44, why.right - 20, why.bottom - 8};
        ui::drawWrapped(dc, r.reason, wt, app.fontSmall, theme::MUTED);

        // ---- decision path (timeline) ----
        RECT pa = {x2, 300, x2 + w2, 464};
        ui::card(dc, pa);
        ui::drawLine(dc, "Decision path", pa.left + 24, pa.top + 14, app.fontBold, theme::TEXT);
        size_t steps = r.path.size() > 4 ? 4 : r.path.size();
        int rowH = 22, y0 = pa.top + 50;
        if (steps > 0) {
            RECT line = {pa.left + 31, y0 + 8, pa.left + 33, y0 + (int)steps * rowH + 8};
            ui::fillRound(dc, line, 2, theme::BORDER, theme::BORDER);
        }
        for (size_t i = 0; i <= steps; ++i) {
            int y = y0 + (int)i * rowH;
            bool last = (i == steps);
            ui::circle(dc, pa.left + 32, y + 9, last ? 7 : 5, last ? theme::LIME_DARK : theme::LIME, last ? theme::LIME_DARK : theme::LIME_DARK);
            RECT t = {pa.left + 52, y, pa.right - 16, y + 20};
            ui::drawText(dc, last ? r.plan.name : r.path[i], t, last ? app.fontBold : app.fontSmall,
                         last ? theme::TEXT : theme::MUTED, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
        }

        // ---- personalisation notes ----
        RECT no = {CX, 476, RIGHT, 616};
        ui::card(dc, no);
        ui::drawLine(dc, "Personalised for you", no.left + 24, no.top + 14, app.fontBold, theme::TEXT);
        std::string notes;
        for (const std::string& s : r.notes) notes += "- " + s + "\n";
        RECT nt = {no.left + 24, no.top + 42, no.right - 24, no.bottom - 8};
        ui::drawWrapped(dc, notes, nt, app.fontSmall, theme::MUTED);

        // timestamp next to the buttons
        RECT st = {RIGHT - 300, 640, RIGHT, 666};
        ui::drawText(dc, stamp_, st, app.fontSmall, theme::MUTED, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }
};

}  // namespace ft