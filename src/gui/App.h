// App.h - shared application state passed to every page
#pragma once
#include <windows.h>
#include <map>
#include <string>
#include "../core/AssessmentHistory.h"
#include "../core/DecisionTree.h"
#include "../core/Models.h"
#include "../core/Recommender.h"
#include "../storage/FileStorage.h"

namespace ft {

class Page;

enum PageId { PG_LOGIN = 0, PG_HOME, PG_ONBOARD, PG_RESULT, PG_TREE, PG_COUNT };

struct App {
    HWND hwnd = nullptr;
    HFONT fontNormal = nullptr, fontSmall = nullptr, fontHeading = nullptr, fontTitle = nullptr, fontBig = nullptr;

    // session
    std::string user;
    UserProfile profile;
    bool profileComplete = false;
    int savedStep = 0;

    // Member 1 data structures
    AssessmentHistory history;  // two stacks: undo / redo
    DecisionTree tree;
    std::map<std::string, WorkoutTemplate> templates;
    Recommendation rec;
    bool haveRec = false;

    // onboarding / navigation state
    int onboardStep = 0;
    bool returnToReview = false;
    int treeReturnPage = PG_HOME;

    Page* pages[PG_COUNT] = {};
    int current = -1;

    void goTo(int page);  // defined in Page.h

    void makeRecommendation(bool save) {
        rec = buildRecommendation(tree, templates, profile);
        haveRec = true;
        if (save) storage::appendRecommendation(user, rec, profile);
    }
};

}  // namespace ft
