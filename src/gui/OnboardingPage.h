// OnboardingPage.h - 8-step fitness assessment. The answers become the Decision Tree's input.
// Undo / Redo use the two stacks inside app.history (AssessmentHistory).
//
//  Step 0 Basic info    1 Goal    2 Experience   3 Environment
//  Step 4 Availability  5 Preferences   6 Limitations   7 Review
#pragma once
#include <cstdio>
#include <cstdlib>
#include "Page.h"

namespace ft {

class OnboardingPage : public Page {
    HWND stepLbl_, titleLbl_, subLbl_, errLbl_;
    HWND age_, height_, weight_, gender_;
    HWND radios_[5];
    HWND dayChecks_[7];
    HWND timeCombo_;
    HWND summary_, editSel_;
    HWND nextBtn_, backBtn_, redoBtn_;
    std::vector<HWND> basic_, avail_, review_;

    static const std::vector<std::string>& options(int step) {
        static const std::vector<std::string> goal{"Weight Loss", "Muscle Gain", "Maintenance"};
        static const std::vector<std::string> exp{"Beginner", "Intermediate", "Advanced"};
        static const std::vector<std::string> env{"Home", "Gym"};
        static const std::vector<std::string> pref{"Cardio", "Strength training", "Bodyweight training",
                                                   "Yoga and flexibility", "Mixed workouts"};
        static const std::vector<std::string> lim{"None", "Knee or lower body", "Back", "Shoulder or upper body"};
        static const std::vector<std::string> none;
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
    static int minutesFor(int idx) { static const int m[4] = {20, 30, 45, 60}; return (idx >= 0 && idx < 4) ? m[idx] : 0; }

public:
    OnboardingPage(App& a) : Page(a) {}
    const char* title() const override { return "Fitness assessment"; }

    void create() override {
        HWND p = app.hwnd;
        auto A = [&](HWND h, std::vector<HWND>* group) { add(h); if (group) group->push_back(h); return h; };

        stepLbl_ = A(ui::label(p, "", 60, 88, 400, 22, app.fontSmall, theme::LIME_DARK), nullptr);
        titleLbl_ = A(ui::label(p, "", 60, 142, 800, 40, app.fontHeading), nullptr);
        subLbl_ = A(ui::label(p, "", 60, 184, 860, 24, app.fontNormal, theme::MUTED), nullptr);
        errLbl_ = A(ui::label(p, "", 60, 528, 800, 24, app.fontNormal, theme::DANGER), nullptr);

        // step 0
        A(ui::label(p, "Age (years)", 60, 230, 200, 20, app.fontSmall, theme::MUTED), &basic_);
        age_ = A(ui::edit(p, ID_OB_AGE, 60, 252, 240, 30, app.fontNormal), &basic_);
        A(ui::label(p, "Height (cm)", 330, 230, 200, 20, app.fontSmall, theme::MUTED), &basic_);
        height_ = A(ui::edit(p, ID_OB_HEIGHT, 330, 252, 240, 30, app.fontNormal), &basic_);
        A(ui::label(p, "Weight (kg)", 600, 230, 200, 20, app.fontSmall, theme::MUTED), &basic_);
        weight_ = A(ui::edit(p, ID_OB_WEIGHT, 600, 252, 240, 30, app.fontNormal), &basic_);
        A(ui::label(p, "Gender (optional)", 60, 305, 200, 20, app.fontSmall, theme::MUTED), &basic_);
        gender_ = A(ui::combo(p, ID_OB_GENDER, 60, 327, 240, app.fontNormal,
                              {"Not specified", "Female", "Male", "Other"}), &basic_);

        // radio steps
        for (int i = 0; i < 5; ++i)
            radios_[i] = A(ui::radio(p, ID_OB_RADIO0 + i, 60, 230 + i * 48, 520, 36, app.fontBig, i == 0), nullptr);

        // step 4
        A(ui::label(p, "Preferred workout days", 60, 230, 300, 20, app.fontSmall, theme::MUTED), &avail_);
        for (int i = 0; i < 7; ++i)
            dayChecks_[i] = A(ui::check(p, ID_OB_DAY0 + i, dayName(i), 60 + (i % 4) * 170, 258 + (i / 4) * 40, 160, 30,
                                        app.fontNormal), &avail_);
        A(ui::label(p, "Time available per session", 60, 355, 300, 20, app.fontSmall, theme::MUTED), &avail_);
        timeCombo_ = A(ui::combo(p, ID_OB_TIME, 60, 378, 240, app.fontNormal,
                                 {"20 minutes", "30 minutes", "45 minutes", "60 minutes"}), &avail_);

        // step 7
        summary_ = A(ui::textBox(p, 60, 225, 520, 285, app.fontNormal), &review_);
        A(ui::label(p, "Need to change something?", 620, 225, 300, 22, app.fontNormal, theme::MUTED), &review_);
        editSel_ = A(ui::combo(p, ID_OB_EDITSEL, 620, 252, 260, app.fontNormal,
                               {"Basic information", "Goal", "Experience", "Environment", "Availability",
                                "Preferences", "Limitations"}), &review_);
        SendMessage(editSel_, CB_SETCURSEL, 0, 0);
        A(ui::button(p, ID_OB_EDITBTN, "Edit this section", 620, 295, 200, 40, app.fontNormal, false), &review_);

        // navigation
        backBtn_ = A(ui::button(p, ID_OB_BACK, "< Undo", 60, 580, 110, 44, app.fontNormal, false), nullptr);
        redoBtn_ = A(ui::button(p, ID_OB_REDO, "Redo >", 180, 580, 110, 44, app.fontNormal, false), nullptr);
        A(ui::button(p, ID_OB_RESTART, "Restart", 300, 580, 110, 44, app.fontNormal, false), nullptr);
        A(ui::button(p, ID_OB_SAVE, "Save && exit", 610, 580, 150, 44, app.fontNormal, false), nullptr);
        nextBtn_ = A(ui::button(p, ID_OB_NEXT, "Next", 780, 580, 160, 44, app.fontNormal, true), nullptr);
    }

    void onEnter() override { showStep(); }

    bool onCommand(int id) override {
        switch (id) {
        case ID_OB_NEXT: onNext(); return true;
        case ID_OB_BACK: onBack(); return true;
        case ID_OB_REDO: onRedo(); return true;
        case ID_OB_RESTART: onRestart(); return true;
        case ID_OB_SAVE: onSaveExit(); return true;
        case ID_OB_EDITBTN: {
            int sel = (int)SendMessage(editSel_, CB_GETCURSEL, 0, 0);
            if (sel >= 0) { app.returnToReview = true; app.onboardStep = sel; showStep(); }
            return true;
        }
        }
        return false;
    }

    void onPaint(HDC dc, const RECT&) override {
        RECT track = {60, 118, 940, 126};
        ui::fillRound(dc, track, 8, RGB(225, 235, 220), RGB(225, 235, 220));
        int w = (int)((track.right - track.left) * ((app.onboardStep + 1) / 8.0));
        RECT fill = {track.left, track.top, track.left + w, track.bottom};
        ui::fillRound(dc, fill, 8, theme::LIME_DARK, theme::LIME_DARK);
    }

private:
    static void setVis(const std::vector<HWND>& g, bool v) { for (HWND h : g) ShowWindow(h, v ? SW_SHOW : SW_HIDE); }
    void setErr(const std::string& s) { ui::setLabel(errLbl_, s, theme::DANGER); }

    // ---------- build the screen for the current step ----------
    void showStep() {
        int s = app.onboardStep;
        if (s < 0) s = 0;
        if (s > 7) s = 7;
        app.onboardStep = s;
        static const char* titles[8][2] = {
            {"Basic information", "Tell us a little about yourself."},
            {"Fitness goal", "What do you want to achieve?"},
            {"Fitness experience", "How would you describe your current level?"},
            {"Workout environment", "Where will you mostly train?"},
            {"Workout availability", "Which days and how long can you train?"},
            {"Workout preferences", "What type of training do you enjoy most?"},
            {"Fitness limitations", "Used only to avoid unsuitable plans - not to diagnose anything."},
            {"Review your profile", "Check your answers, then generate your plan."}};
        ui::setLabel(stepLbl_, "STEP " + str(s + 1) + " OF 8", theme::LIME_DARK);
        ui::setLabel(titleLbl_, titles[s][0], theme::TEXT);
        ui::setLabel(subLbl_, titles[s][1], theme::MUTED);
        setErr("");

        setVis(basic_, s == 0);
        setVis(avail_, s == 4);
        setVis(review_, s == 7);

        const std::vector<std::string>& opts = options(s);
        std::string* f = field(app.profile, s);
        for (size_t i = 0; i < 5; ++i) {
            bool v = i < opts.size();
            if (v) {
                SetWindowTextA(radios_[i], opts[i].c_str());
                SendMessage(radios_[i], BM_SETCHECK, (f && *f == opts[i]) ? BST_CHECKED : BST_UNCHECKED, 0);
            }
            ShowWindow(radios_[i], v ? SW_SHOW : SW_HIDE);
        }

        const UserProfile& p = app.profile;
        if (s == 0) {
            char buf[32];
            SetWindowTextA(age_, p.age > 0 ? str(p.age).c_str() : "");
            std::snprintf(buf, sizeof buf, "%g", p.heightCm);
            SetWindowTextA(height_, p.heightCm > 0 ? buf : "");
            std::snprintf(buf, sizeof buf, "%g", p.weightKg);
            SetWindowTextA(weight_, p.weightKg > 0 ? buf : "");
            int g = 0;
            const char* gs[4] = {"Not specified", "Female", "Male", "Other"};
            for (int i = 0; i < 4; ++i) if (p.gender == gs[i]) g = i;
            SendMessage(gender_, CB_SETCURSEL, g, 0);
        } else if (s == 4) {
            for (int i = 0; i < 7; ++i) SendMessage(dayChecks_[i], BM_SETCHECK, p.days[i] ? BST_CHECKED : BST_UNCHECKED, 0);
            int idx = -1;
            for (int i = 0; i < 4; ++i) if (minutesFor(i) == p.sessionMinutes) idx = i;
            SendMessage(timeCombo_, CB_SETCURSEL, idx, 0);
        } else if (s == 7) {
            SetWindowTextA(summary_, summaryText().c_str());
        }

        SetWindowTextA(nextBtn_, s == 7 ? "Generate plan" : "Next");
        EnableWindow(backBtn_, app.returnToReview || app.history.canUndo());
        SetWindowTextA(backBtn_, app.returnToReview ? "Cancel" : "< Undo");
        EnableWindow(redoBtn_, app.history.canRedo());
        InvalidateRect(app.hwnd, nullptr, TRUE);
    }

    std::string summaryText() const {
        const UserProfile& p = app.profile;
        char buf[200];
        std::string days;
        for (int i = 0; i < 7; ++i) if (p.days[i]) days += (days.empty() ? "" : ", ") + std::string(dayName(i));
        std::snprintf(buf, sizeof buf, "Age: %d\r\nHeight: %g cm\r\nWeight: %g kg\r\nGender: %s\r\n", p.age, p.heightCm,
                      p.weightKg, p.gender.c_str());
        std::string t = buf;
        t += "\r\nGoal: " + p.goal + "\r\nExperience: " + p.experience + "\r\nEnvironment: " + p.environment;
        t += "\r\n\r\nTraining days: " + (days.empty() ? std::string("-") : days);
        t += "\r\nTime per session: " + str(p.sessionMinutes) + " minutes";
        t += "\r\nPreferred training: " + p.preference + "\r\nLimitations: " + p.limitation;
        return t;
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
            int g = (int)SendMessage(gender_, CB_GETCURSEL, 0, 0);
            const char* gs[4] = {"Not specified", "Female", "Male", "Other"};
            out.gender = gs[g >= 0 && g < 4 ? g : 0];
            return true;
        }
        if (step == 4) {
            int n = 0;
            for (int i = 0; i < 7; ++i) {
                out.days[i] = SendMessage(dayChecks_[i], BM_GETCHECK, 0, 0) == BST_CHECKED;
                if (out.days[i]) ++n;
            }
            if (n == 0) { err = "Please choose at least one training day."; return false; }
            int m = minutesFor((int)SendMessage(timeCombo_, CB_GETCURSEL, 0, 0));
            if (m == 0) { err = "Please choose how much time you have per session."; return false; }
            out.sessionMinutes = m;
            return true;
        }
        std::string* f = field(out, step);
        if (f) {
            const std::vector<std::string>& opts = options(step);
            for (size_t i = 0; i < opts.size(); ++i)
                if (SendMessage(radios_[i], BM_GETCHECK, 0, 0) == BST_CHECKED) { *f = opts[i]; return true; }
            err = "Please select one option to continue.";
            return false;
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
        if (!app.profile.isComplete()) { setErr("Some answers are missing - use 'Edit this section'."); return; }
        saveDraft(true);
        app.makeRecommendation(true);
        app.goTo(PG_RESULT);
    }
};

}  // namespace ft
