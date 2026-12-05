// ResultPage.h - Workout Recommendation screen: plan, reason, decision path, personalisation notes
#pragma once
#include "Page.h"

namespace ft {

class ResultPage : public Page {
    HWND name_ = nullptr, sub_ = nullptr, body_ = nullptr;

public:
    using Page::Page;
    const char* title() const override { return "Your recommendation"; }

    void create() override {
        HWND p = app.hwnd;
        add(ui::label(p, "RECOMMENDED FOR YOU", 60, 88, 400, 20, app.fontSmall, theme::LIME_DARK));
        name_ = add(ui::label(p, "", 60, 110, 880, 40, app.fontHeading));
        sub_ = add(ui::label(p, "", 60, 152, 880, 22, app.fontNormal, theme::MUTED));
        body_ = add(ui::textBox(p, 60, 185, 880, 330, app.fontNormal));
        add(ui::button(p, ID_RES_REGEN, "Regenerate plan", 60, 545, 180, 44, app.fontNormal, true));
        add(ui::button(p, ID_RES_EDIT, "Edit my answers", 255, 545, 170, 44, app.fontNormal, false));
        add(ui::button(p, ID_RES_TREE, "View decision tree", 440, 545, 190, 44, app.fontNormal, false));
        add(ui::button(p, ID_RES_HOME, "Home", 800, 545, 140, 44, app.fontNormal, false));
    }

    void onEnter() override { refresh("Generated " + app.rec.timestamp); }

    bool onCommand(int id) override {
        switch (id) {
        case ID_RES_REGEN:  // re-runs the decision tree on the saved assessment state
            app.makeRecommendation(true);
            refresh("Regenerated from your saved answers at " + app.rec.timestamp);
            return true;
        case ID_RES_EDIT:
            app.returnToReview = false;
            app.onboardStep = 7;  // jump to the review step; history stack is kept
            app.goTo(PG_ONBOARD);
            return true;
        case ID_RES_TREE:
            app.treeReturnPage = PG_RESULT;
            app.goTo(PG_TREE);
            return true;
        case ID_RES_HOME: app.goTo(PG_HOME); return true;
        }
        return false;
    }

private:
    void refresh(const std::string& subtitle) {
        const Recommendation& r = app.rec;
        ui::setLabel(name_, r.plan.name + "  (" + r.plan.id + ")", theme::TEXT);
        ui::setLabel(sub_, subtitle + "   |   " + str(r.plan.sessionsPerWeek) + " sessions per week",
                     theme::MUTED);
        std::string t = "ABOUT THIS PLAN\r\n" + r.plan.description + "\r\n\r\nEXERCISES\r\n";
        for (const std::string& e : r.plan.exercises) t += "  - " + e + "\r\n";
        t += "\r\nWHY THIS PLAN\r\n" + r.reason + "\r\n\r\nDECISION PATH\r\n";
        int n = 1;
        for (const std::string& s : r.path) t += "  " + str(n++) + ". " + s + "\r\n";
        t += "  => " + r.plan.name + (r.usedDefault ? "  (default plan - no rule matched)" : "") + "\r\n";
        t += "\r\nPERSONALISED FOR YOU\r\n";
        for (const std::string& s : r.notes) t += "  - " + s + "\r\n";
        SetWindowTextA(body_, t.c_str());
    }
};

}  // namespace ft
