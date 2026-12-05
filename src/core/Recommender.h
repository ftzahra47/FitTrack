// Recommender.h - turns a completed profile into a personalised workout recommendation (Member 1)
#pragma once
#include <map>
#include <string>
#include <vector>
#include "DecisionTree.h"
#include "Models.h"

namespace ft {

struct Recommendation {
    WorkoutTemplate plan;
    std::string reason;                          // why this plan was chosen
    std::vector<std::string> path;               // decision path, step by step
    std::vector<const DecisionNode*> pathNodes;  // same path as nodes (for the visualizer)
    std::vector<std::string> notes;              // personalisation notes
    std::string timestamp;
    bool usedDefault = false;
};

Recommendation buildRecommendation(const DecisionTree& tree,
                                   const std::map<std::string, WorkoutTemplate>& templates,
                                   const UserProfile& profile);

}  // namespace ft
