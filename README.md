# FitTrack - Member 1: Intelligent Fitness Recommendation Manager

A Windows desktop app (C++17, Win32 GUI, plain text files instead of a database).
Users register, complete an 8-step fitness assessment, and a **Decision Tree** built from scratch
recommends a workout plan and explains the path it took. Answers can be undone / redone using **two Stacks**.

## Features and where the code lives

| Feature | File |
|---|---|
| Data models (profile, template) | `src/member1/core/Models.h` |
| Stack (linked list, from scratch) | `src/member1/core/Stack.h` |
| Undo / redo of answers (2 stacks) | `src/member1/core/AssessmentHistory.h` |
| Decision tree: build, insert / search / modify / remove rules, traversal with backtracking | `src/member1/core/DecisionTree.h/.cpp` |
| Recommendation + reason + personalisation notes | `src/member1/core/Recommender.h/.cpp` |
| File storage (accounts, profiles, templates, rules, history) | `src/member1/storage/FileStorage.h/.cpp` |
| Window, sidebar, painting, button styles, navigation | `src/main.cpp` |
| Colours / widget helpers / shared state | `src/member1/gui/Theme.h`, `Widgets.h`, `App.h`, `Page.h`, `Ids.h` |
| Login + registration (split-screen) | `src/member1/gui/LoginPage.h` |
| Home dashboard (stat cards, weekly strip, progress ring, recent plans) | `src/member1/gui/HomePage.h` |
| 8-step onboarding with step tracker and option cards (undo / redo / restart / save & continue / review) | `src/member1/gui/OnboardingPage.h` |
| Recommendation screen (plan, reason, path, regenerate) | `src/member1/gui/ResultPage.h` |
| Decision tree visualizer (highlighted path) | `src/member1/gui/TreePage.h` |
| Workout plans (editable) | `data/workout_templates.txt` |
| Decision rules (editable) | `data/decision_rules.txt` |

Rule format: `Goal|Experience|Environment|Session time|TemplateId`, `*` = any answer.
Session time: Short (<=30 min), Medium (45 min), Long (60 min).

## Setup on Windows + VS Code

1. **Install VS Code**: https://code.visualstudio.com
2. **Install MSYS2** (gives you the g++ compiler): https://www.msys2.org and run the installer.
3. Open the **"MSYS2 UCRT64"** terminal from the Start menu and run:
   ```
   pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
   ```
   (press Enter to accept all)
4. Add this folder to your Windows PATH: `C:\msys64\ucrt64\bin`
   (Start -> "Edit the system environment variables" -> Environment Variables -> Path -> New).
5. Close and reopen VS Code, then check in a VS Code terminal: `g++ --version` and `windres --version`
   should both print a version.
6. In VS Code install the extension **C/C++** (by Microsoft).
7. **File -> Open Folder...** and choose the `FitTrack` folder.

## Build and run

- Press **Ctrl+Shift+B** (runs "Build FitTrack"), or in the terminal: `build.bat`
- This creates `FitTrack.exe` in the project folder. Double-click it, or run
  **Terminal -> Run Task -> Run FitTrack**.
- Keep the `data` folder next to `FitTrack.exe` (it must stay in the same place).

Quick test: Create account -> answer the 8 steps -> see the plan -> "View decision tree".
Try **Undo** / **Redo**, change your goal from the review screen, and press **Regenerate plan**.

## Upload to GitHub

1. Install Git: https://git-scm.com/download/win
2. Create an empty repository on https://github.com (button **New**, name it `FitTrack`,
   do NOT tick "Add a README").
3. In the VS Code terminal, inside the project folder:
   ```
   git init
   git add .
   git commit -m "Member 1: decision tree, stack, onboarding GUI"
   git branch -M main
   git remote add origin https://github.com/YOUR-USERNAME/FitTrack.git
   git push -u origin main
   ```
   If git asks who you are, run once:
   `git config --global user.name "Your Name"` and `git config --global user.email "you@example.com"`.
4. Later changes: `git add .` -> `git commit -m "what you changed"` -> `git push`.
5. Teammates: `git clone https://github.com/YOUR-USERNAME/FitTrack.git`, and each member works in
   their own files / branch (`git checkout -b member2`) to avoid conflicts.

`.gitignore` already skips the `.exe`, `build/` and the per-user files in `data/users/`.

## Notes
- Passwords are stored as a simple hash. Good enough for a course project, not for real security.
- Not done yet: animated page transitions, GUI for editing decision rules (the code for it exists:
  `insertRule / modifyRule / removeRule / saveRules`), alternative-plan suggestions.