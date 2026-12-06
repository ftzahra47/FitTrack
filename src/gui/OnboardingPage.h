// OnboardingPage.h - 8-step fitness assessment. The answers become the Decision Tree's input.
// Undo / Redo use the two stacks inside app.history (AssessmentHistory).
//
//  Step 0 Basic info    1 Goal    2 Experience   3 Environment
//  Step 4 Schedule      5 Style   6 Limitations  7 Review
#pragma once
#include <cstdio>
#include <cstdlib>
#include "Page.h"

namespace ft {

class OnboardingPage : public Page {
    struct Opt { const char* title; const char* desc; };
    enum { CT = 184, BY = 624 };  // content top, button row

    HWND age_, height_, weight_;
    HWND gender_[4], opt_[5], day_[7], time_[4], editLink_[7];
    HWND nextBtn_, backBtn_, redoBtn_;
    std::vector<HWND> basic_, avail_, review_;
    int selOpt_ = -1;
    std::string err_;

    static const std::vector<Opt>& options(int step) {
        static const std::vector<Opt> goal = {{"Weight Loss", "Burn fat and feel lighter"},
                                              {"Muscle Gain", "Build size and strength"},
                                              {"Maintenance", "Stay fit and keep your routine"}};
        static const std::vector<Opt> exp = {{"Beginner", "New to exercise or returning after a break"},
                                             {"Intermediate", "Train regularly and know the basics"},
                                             {"Advanced", "Years of consistent training"}};
        static const std::vector<Opt> env = {{"Home", "Bodyweight, bands and dumbbells"},
                                             {"Gym", "Machines, barbells and cables"}};
        static const std::vector<Opt> pref = {{"Cardio", "Running, cycling and intervals"},
                                              {"Strength training", "Weights and resistance work"},
                                              {"Bodyweight training", "Push-ups, squats, calisthenics"},
                                              {"Yoga and flexibility", "Mobility and stretching"},
                                              {"Mixed workouts", "A bit of everything"}};
        static const std::vector<Opt> lim = {{"None", "No restrictions"},
                                             {"Knee or lower body", "Go easy on impact and deep squats"},
                                             {"Back", "Avoid heavy spinal loading"},
                                             {"Shoulder or upper body", "Avoid heavy overhead work"}};
        static const std::vector<Opt> none;
        switch (step) {
        case 1: return goal;
        case 2: return exp;
        case 3: return env;
        case 5: return pref;
        case 6: return lim;
        }
        return none;
    }
    static std::string* field(UserProfile& p, int step) {
        switch (step) {
        case 1: return &p.goal;
        case 2: return &p.experience;
        case 3: return &p.environment;
        case 5: return &p.preference;
        case 6: return &p.limitation;
        }
        return nullptr;
    }
    static const char* genderName(int i) { static const char* g[4] = {"Not specified", "Female", "Male", "Other"}; return g[i]; }
    static int minutesFor(int i) { static const int m[4] = {20, 30, 45, 60}; return (i >= 0 && i < 4) ? m[i] : 0; }
    static std::string shortDay(int i) { return std::string(dayName(i)).substr(0, 3); }

    static RECT tileRect(int i) {
        int w = (layout::CW - 20) / 2;
        int x = layout::CX + (i % 2) * (w + 20), y = CT + (i / 2) * 92;
        RECT r = {x, y, x + w, y + 80};
        return r;
    }
    static RECT frameRect(int i) {
        int fw = (layout::CW - 56 - 40) / 3;
        int x = layout::CX + 28 + i * (fw + 20);
        RECT r = {x, CT + 46, x + fw, CT + 98};
        return r;
    }

public:
    explicit OnboardingPage(App& a) : Page(a) {}

    void create() override {
        using namespace layout;
        HWND p = app.hwnd;
        auto A = [&](HWND h, std::vector<HWND>* group) { add(h); if (group) group->push_back(h); return h; };

        // step 0: three text boxes (frames are painted behind them) + gender chips
        HWND* edits[3] = {&age_, &height_, &weight_};
        for (int i = 0; i < 3; ++i) {
            RECT f = frameRect(i);
            *edits[i] = A(ui::edit(p, ID_OB_AGE + i, f.left + 18, f.top + 12, f.right - f.left - 36, 28, app.fontInput), &basic_);
        }
        for (int i = 0; i < 4; ++i)
            gender_[i] = A(ui::button(p, ID_OB_GENDER0 + i, genderName(i), CX + 28 + i * 162, CT + 144, 150, 44,
                                      app.fontNormal, ui::BTN_CHIP), &basic_);

        // option cards (re-used by steps 1, 2, 3, 5, 6)
        for (int i = 0; i < 5; ++i)
            opt_[i] = A(ui::button(p, ID_OB_RADIO0 + i, "", 0, 0, 10, 10, app.fontNormal, ui::BTN_CARD), nullptr);

        // step 4: day chips + time chips
        for (int i = 0; i < 7; ++i)
            day_[i] = A(ui::button(p, ID_OB_DAY0 + i, shortDay(i).c_str(), CX + 28 + i * 119, CT + 48, 106, 50,
                                   app.fontBold, ui::BTN_CHIP), &avail_);
        static const char* tl[4] = {"20 min", "30 min", "45 min", "60 min"};
        for (int i = 0; i < 4; ++i)
            time_[i] = A(ui::button(p, ID_OB_TIME0 + i, tl[i], CX + 28 + i * 204, CT + 148, 190, 50, app.fontBold,
                                    ui::BTN_CHIP), &avail_);

        // step 7: "Edit" links on the review tiles
        for (int i = 0; i < 7; ++i) {
            RECT t = tileRect(i);
            editLink_[i] = A(ui::button(p, ID_OB_EDITBTN + i, "Edit", t.right - 76, t.top + 14, 56, 30, app.fontBold,
                                        ui::BTN_LINK), &review_);
        }

        // navigation row
        backBtn_ = A(ui::button(p, ID_OB_BACK, "Undo", CX, BY, 120, 46, app.fontBold, ui::BTN_SECONDARY), nullptr);
        redoBtn_ = A(ui::button(p, ID_OB_REDO, "Redo", CX + 132, BY, 120, 46, app.fontBold, ui::BTN_SECONDARY), nullptr);
        A(ui::button(p, ID_OB_RESTART, "Restart", CX + 264, BY, 120, 46, app.fontBold, ui::BTN_SECONDARY), nullptr);
        A(ui::button(p, ID_OB_SAVE, "Save && exit", RIGHT - 190 - 12 - 170, BY, 170, 46, app.fontBold, ui::BTN_SECONDARY), nullptr);
        nextBtn_ = A(ui::button(p, ID_OB_NEXT, "Next", RIGHT - 190, BY, 190, 46, app.fontBold, ui::BTN_PRIMARY), nullptr);
    }

    void onEnter() override { showStep(); }

    bool onCommand(int id) override {
        if (id >= ID_OB_RADIO0 && id < ID_OB_RADIO0 + 5) {  // option card (single choice)
            selOpt_ = id - ID_OB_RADIO0;
            for (int i = 0; i < 5; ++i) ui::setSelected(opt_[i], i == selOpt_);
            clearErr();
            return true;
        }
        if (id >= ID_OB_GENDER0 && id < ID_OB_GENDER0 + 4) {
            for (int i = 0; i < 4; ++i) ui::setSelected(gender_[i], ID_OB_GENDER0 + i == id);
            return true;
        }
        if (id >= ID_OB_TIME0 && id < ID_OB_TIME0 + 4) {
            for (int i = 0; i < 4; ++i) ui::setSelected(time_[i], ID_OB_TIME0 + i == id);
            clearErr();
            return true;
        }
        if (id >= ID_OB_DAY0 && id < ID_OB_DAY0 + 7) {  // day chips toggle
            HWND h = day_[id - ID_OB_DAY0];
            ui::setSelected(h, !ui::isSelected(h));
            clearErr();
            return true;
        }
        if (id >= ID_OB_EDITBTN && id < ID_OB_EDITBTN + 7) {  // edit a section from the review screen
            app.returnToReview = true;
            app.onboardStep = id - ID_OB_EDITBTN;
            showStep();
            return true;
        }
        switch (id) {
        case ID_OB_NEXT: onNext(); return true;
        case ID_OB_BACK: onBack(); return true;
        case ID_OB_REDO: onRedo(); return true;
        case ID_OB_RESTART: onRestart(); return true;
        case ID_OB_SAVE: onSaveExit(); return true;
        }
        return false;
    }

    void onPaint(HDC dc, const RECT&) override {
        using namespace layout;
        int s = app.onboardStep;
        static const char* names[8] = {"Basics", "Goal", "Level", "Where", "Schedule", "Style", "Limits", "Review"};
        static const char* titles[8][2] = {
            {"Tell us about you", "We use this to personalise your plan."},
            {"What is your goal?", "Pick the one that matters most right now."},
            {"What is your experience?", "Be honest - we will match the difficulty."},
            {"Where do you train?", "We will only suggest exercises you can do."},
            {"When can you train?", "Choose your days and how long each session can be."},
            {"What do you enjoy?", "Your favourite style is added to every session."},
            {"Any limitations?", "Used only to avoid unsuitable plans - not to diagnose anything."},
            {"Review your profile", "Check your answers, then generate your plan."}};

        // ---- step tracker ----
        ui::drawLine(dc, "STEP " + str(s + 1) + " OF 8", CX, 10, app.fontSmall, theme::LIME_DARK);
        int x0 = CX + 18, span = CW - 36;
        for (int i = 0; i < 7; ++i) {  // connecting lines
            int xa = x0 + i * span / 7 + 18, xb = x0 + (i + 1) * span / 7 - 18;
            RECT l = {xa, 46, xb, 50};
            ui::fillRound(dc, l, 4, i < s ? theme::LIME_DARK : theme::BORDER, i < s ? theme::LIME_DARK : theme::BORDER);
        }
        for (int i = 0; i < 8; ++i) {
            int cx = x0 + i * span / 7, cy = 48;
            if (i < s) ui::badge(dc, cx, cy, 16, theme::LIME_DARK, str(i + 1), app.fontSmall, theme::WHITE);
            else if (i == s) {
                ui::circle(dc, cx, cy, 19, theme::PALE, theme::PALE);
                ui::badge(dc, cx, cy, 16, theme::LIME, str(i + 1), app.fontBold, theme::HEADER);
            } else {
                ui::circle(dc, cx, cy, 16, theme::WHITE, theme::BORDER, 2);
                RECT n = {cx - 16, cy - 16, cx + 16, cy + 16};
                ui::drawText(dc, str(i + 1), n, app.fontSmall, theme::MUTED, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            RECT lb = {cx - 50, 72, cx + 50, 90};
            ui::drawText(dc, names[i], lb, app.fontCaption, i == s ? theme::TEXT : theme::MUTED, DT_CENTER | DT_SINGLELINE);
        }

        ui::drawLine(dc, titles[s][0], CX, 98, app.fontHeading, theme::TEXT);
        ui::drawLine(dc, titles[s][1], CX, 142, app.fontNormal, theme::MUTED);

        // ---- step bodies ----
        if (s == 0) {
            RECT c = {CX, CT, RIGHT, CT + 216};
            ui::card(dc, c);
            const char* labels[3] = {"Age (years)", "Height (cm)", "Weight (kg)"};
            for (int i = 0; i < 3; ++i) {
                RECT f = frameRect(i);
                ui::drawLine(dc, labels[i], f.left, CT + 20, app.fontBold, theme::TEXT);
                drawFrame(dc, f, i == 0 ? age_ : i == 1 ? height_ : weight_);
            }
            ui::drawLine(dc, "Gender (optional)", CX + 28, CT + 118, app.fontBold, theme::TEXT);
        } else if (s == 4) {
            RECT c = {CX, CT, RIGHT, CT + 236};
            ui::card(dc, c);
            ui::drawLine(dc, "Preferred workout days", CX + 28, CT + 20, app.fontBold, theme::TEXT);
            ui::drawLine(dc, "Time available per session", CX + 28, CT + 120, app.fontBold, theme::TEXT);
        } else if (s == 7) {
            for (int i = 0; i < 8; ++i) {
                RECT t = tileRect(i);
                if (i == 7) {
                    ui::fillRound(dc, t, 24, theme::LIME, theme::LIME);
                    ui::drawLine(dc, "All set?", t.left + 22, t.top + 14, app.fontBig, theme::HEADER);
                    RECT d = {t.left + 22, t.top + 42, t.right - 16, t.bottom - 8};
                    ui::drawWrapped(dc, "Press Generate plan to see your recommendation.", d, app.fontSmall, theme::HEADER);
                    continue;
                }
                ui::card(dc, t, 22);
                static const char* secs[7] = {"BASIC INFORMATION", "GOAL", "EXPERIENCE", "ENVIRONMENT", "SCHEDULE", "STYLE", "LIMITATIONS"};
                ui::drawLine(dc, secs[i], t.left + 22, t.top + 14, app.fontCaption, theme::MUTED);
                RECT v = {t.left + 22, t.top + 36, t.right - 90, t.bottom - 6};
                ui::drawWrapped(dc, sectionValue(i), v, app.fontBold, theme::TEXT);
            }
        }

        if (!err_.empty()) ui::drawLine(dc, err_, CX, 584, app.fontNormal, theme::DANGER);
    }

private:
    void drawFrame(HDC dc, RECT r, HWND editCtl) {
        bool focus = GetFocus() == editCtl;
        ui::fillRound(dc, r, 18, theme::WHITE, focus ? theme::LIME_DARK : theme::BORDER, focus ? 2 : 1);
    }

    void clearErr() { if (!err_.empty()) { err_.clear(); app.refresh(); } }
    void setErr(const std::string& s) { err_ = s; app.refresh(); }

    std::string sectionValue(int i) const {
        const UserProfile& p = app.profile;
        char buf[160];
        switch (i) {
        case 0:
            std::snprintf(buf, sizeof buf, "%d yrs  |  %g cm  |  %g kg  |  %s", p.age, p.heightCm, p.weightKg, p.gender.c_str());
            return buf;
        case 1: return p.goal.empty() ? "-" : p.goal;
        case 2: return p.experience.empty() ? "-" : p.experience;
        case 3: return p.environment.empty() ? "-" : p.environment;
        case 4: {
            std::string d;
            for (int k = 0; k < 7; ++k) if (p.days[k]) d += (d.empty() ? "" : ", ") + shortDay(k);
            return (d.empty() ? std::string("-") : d) + "  |  " + str(p.sessionMinutes) + " min";
        }
        case 5: return p.preference.empty() ? "-" : p.preference;
        case 6: return p.limitation.empty() ? "-" : p.limitation;
        }
        return "";
    }

    // ---------- build the screen for the current step ----------
    void showStep() {
        int s = app.onboardStep;
        if (s < 0) s = 0;
        if (s > 7) s = 7;
        app.onboardStep = s;
        err_.clear();

        auto vis = [](const std::vector<HWND>& g, bool v) { for (HWND h : g) ShowWindow(h, v ? SW_SHOW : SW_HIDE); };
        vis(basic_, s == 0);
        vis(avail_, s == 4);
        vis(review_, s == 7);

        // option cards
        const std::vector<Opt>& opts = options(s);
        const std::string* f = field(app.profile, s);
        selOpt_ = -1;
        size_t n = opts.size();
        int cols = n <= 3 ? (int)n : (n == 4 ? 2 : 3);
        int cw = cols > 0 ? (layout::CW - (cols - 1) * 16) / cols : 0;
        for (size_t i = 0; i < 5; ++i) {
            bool v = i < n;
            if (v) {
                SetWindowTextA(opt_[i], (std::string(opts[i].title) + "\n" + opts[i].desc).c_str());
                ui::place(opt_[i], layout::CX + (int)(i % cols) * (cw + 16), CT + (int)(i / cols) * 166, cw, 150);
                bool sel = f && *f == opts[i].title;
                if (sel) selOpt_ = (int)i;
                ui::setSelected(opt_[i], sel);
            }
            ShowWindow(opt_[i], v ? SW_SHOW : SW_HIDE);
        }

        const UserProfile& p = app.profile;
        if (s == 0) {
            char buf[32];
            SetWindowTextA(age_, p.age > 0 ? str(p.age).c_str() : "");
            std::snprintf(buf, sizeof buf, "%g", p.heightCm);
            SetWindowTextA(height_, p.heightCm > 0 ? buf : "");
            std::snprintf(buf, sizeof buf, "%g", p.weightKg);
            SetWindowTextA(weight_, p.weightKg > 0 ? buf : "");
            bool any = false;
            for (int i = 0; i < 4; ++i) { bool on = p.gender == genderName(i); any = any || on; ui::setSelected(gender_[i], on); }
            if (!any) ui::setSelected(gender_[0], true);
        } else if (s == 4) {
            for (int i = 0; i < 7; ++i) ui::setSelected(day_[i], p.days[i]);
            for (int i = 0; i < 4; ++i) ui::setSelected(time_[i], minutesFor(i) == p.sessionMinutes);
        }

        SetWindowTextA(nextBtn_, s == 7 ? "Generate plan" : "Next");
        EnableWindow(backBtn_, app.returnToReview || app.history.canUndo());
        SetWindowTextA(backBtn_, app.returnToReview ? "Cancel" : "Undo");
        EnableWindow(redoBtn_, app.history.canRedo());
        app.refresh();
    }

    // ---------- read + validate the answer of one step ----------
    static bool parseNumber(const std::string& s, double& out) {
        char* end = nullptr;
        out = std::strtod(s.c_str(), &end);
        return !s.empty() && end && *end == '\0';
    }

    bool readAnswer(int step, UserProfile& out, std::string& err) {
        if (step == 0) {
            double a, h, w;
            if (!parseNumber(ui::text(age_), a) || a < 10 || a > 100) { err = "Please enter an age between 10 and 100."; return false; }
            if (!parseNumber(ui::text(height_), h) || h < 100 || h > 250) { err = "Please enter a height between 100 and 250 cm."; return false; }
            if (!parseNumber(ui::text(weight_), w) || w < 25 || w > 300) { err = "Please enter a weight between 25 and 300 kg."; return false; }
            out.age = (int)a; out.heightCm = h; out.weightKg = w;
            out.gender = genderName(0);
            for (int i = 0; i < 4; ++i) if (ui::isSelected(gender_[i])) out.gender = genderName(i);
            return true;
        }
        if (step == 4) {
            int n = 0;
            for (int i = 0; i < 7; ++i) { out.days[i] = ui::isSelected(day_[i]); if (out.days[i]) ++n; }
            if (n == 0) { err = "Please choose at least one training day."; return false; }
            int m = 0;
            for (int i = 0; i < 4; ++i) if (ui::isSelected(time_[i])) m = minutesFor(i);
            if (m == 0) { err = "Please choose how much time you have per session."; return false; }
            out.sessionMinutes = m;
            return true;
        }
        std::string* f = field(out, step);
        if (f) {
            const std::vector<Opt>& opts = options(step);
            if (selOpt_ < 0 || selOpt_ >= (int)opts.size()) { err = "Please select one option to continue."; return false; }
            *f = opts[selOpt_].title;
        }
        return true;
    }

    void saveDraft(bool complete) {
        storage::saveProfile(app.user, app.profile, app.onboardStep, complete);
        app.savedStep = app.onboardStep;
        app.profileComplete = complete;
    }

    // ---------- navigation (this is where the stacks are used) ----------
    void onNext() {
        int s = app.onboardStep;
        if (s == 7) { finish(); return; }
        UserProfile updated = app.profile;
        std::string err;
        if (!readAnswer(s, updated, err)) { setErr(err); return; }
        app.history.recordAnswer(s, app.profile, updated);  // push answer on the undo stack
        app.profile = updated;
        if (app.returnToReview) { app.onboardStep = 7; app.returnToReview = false; }
        else app.onboardStep = s + 1;
        storage::saveProfile(app.user, app.profile, app.onboardStep, app.profileComplete);
        app.savedStep = app.onboardStep;
        showStep();
    }

    void onBack() {
        if (app.returnToReview) {  // cancel an edit started from the review screen
            app.returnToReview = false;
            app.onboardStep = 7;
            showStep();
            return;
        }
        AnswerEntry e;
        if (app.history.undoLast(e)) {  // pop undo stack -> push redo stack -> restore state
            app.profile = e.before;
            app.onboardStep = e.step;
            showStep();
        }
    }

    void onRedo() {
        AnswerEntry e;
        if (app.history.redoLast(e)) {  // pop redo stack -> push undo stack -> restore answer
            app.profile = e.after;
            app.onboardStep = e.step + 1;
            app.returnToReview = false;
            showStep();
        }
    }

    void onRestart() {
        if (MessageBoxA(app.hwnd, "Clear all answers and start again?", "Restart assessment",
                        MB_YESNO | MB_ICONQUESTION) != IDYES) return;
        app.history.clear();  // clear both stacks
        app.profile = UserProfile();
        app.profileComplete = false;
        app.returnToReview = false;
        app.onboardStep = 0;
        showStep();
    }

    void onSaveExit() {
        storage::saveProfile(app.user, app.profile, app.onboardStep, app.profileComplete);
        app.savedStep = app.onboardStep;
        app.returnToReview = false;
        app.goTo(PG_HOME);
    }

    void finish() {
        if (!app.profile.isComplete()) { setErr("Some answers are missing - use the Edit links."); return; }
        saveDraft(true);
        app.makeRecommendation(true);
        app.goTo(PG_RESULT);
    }
};

}  // namespace ft