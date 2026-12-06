# FitTrack - handover notes (for another AI agent or teammate)

## Project
University DSA project "FitTrack" (C++17, Win32 GUI, text files instead of SQLite), 4 members.
Windows only, build with MinGW g++ via `build.bat` (see README.md). Keep it simple.

## Done: Member 1 (Intelligent Fitness Recommendation Manager)
- Decision Tree from scratch (`src/member1/core/DecisionTree.*`), rules in `data/decision_rules.txt`,
  insert / search / modify / remove rules, traversal with wildcard + backtracking, path output.
- Stack from scratch (`Stack.h`) used twice in `AssessmentHistory.h` (undo + redo).
- Recommender (reason + personalisation notes), file storage (accounts, profiles, history).
- GUI (Win32 + GDI, modern card UI: dark-green sidebar, lime accents, rounded cards, option cards, step tracker, progress ring): Login/Register, Home, 8-step onboarding, Recommendation,
  Decision-Tree visualizer. Pages are classes derived from `Page` (src/member1/gui/*.h); shared state is `App`. Pages draw ALL their text and cards in `onPaint()` (no label controls) and only create buttons/edit boxes. Button looks (primary, secondary, nav, card, chip, link) are chosen with `ui::BTN_*` and painted in `main.cpp drawButton`. Sidebar buttons live in `App::chrome`.
  Add a new screen = new `XxxPage.h`, a `PG_XXX` entry in `App.h`, control ids in `Ids.h`,
  create it in `main.cpp` WinMain.
- Verified: compiles warning-free; core logic and storage tested. GUI was not run on a real Windows
  desktop by the author - if a layout glitch appears, adjust coordinates in the page `create()`.

## Still to do
- Member 1 extras: rule-editor screen (core API already exists), animated step transitions.
- Member 2: Exercise library - BST keyed by calories (+ exercise id tie-break), insert/search/delete (all 3
  cases), 3 traversals, min/max, Heap for top exercises, comparison screen, BST visualizer, file storage
  (`data/exercises.txt`).
- Member 3: Weekly planner - General Tree (Plan > Week > Day > Exercise > sets/reps/duration), Queue for
  upcoming workouts, hierarchy visualizer, files for plans.
- Member 4: Doubly linked list workout history, Graph (exercise / muscle group / category), diet planner,
  water tracker, progress dashboard, intelligence center, files for logs.
- Integration: Home page needs buttons for each member's screens; Member 3 can reuse
  `app.rec.plan.exercises` to pre-fill a weekly plan.