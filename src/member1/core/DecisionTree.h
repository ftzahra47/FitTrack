// DecisionTree.h - decision tree built from scratch (Member 1)
//
// Levels (fixed order): Goal -> Experience -> Environment -> Session time.
// Every rule is a path through these levels ("*" = matches any answer) ending in a template id.
// Rules can be inserted, searched, modified and removed; they live in data/decision_rules.txt.
#pragma once
#include <string>
#include <vector>
#include "Models.h"

namespace ft {

struct DecisionNode {
    std::string label;       // the answer that leads here ("Weight Loss", "*", ...)
    std::string question;    // the attribute asked at this node's children ("Experience", ...)
    std::string templateId;  // non-empty => this node can end in a workout plan
    std::vector<DecisionNode*> children;

    DecisionNode(const std::string& l, const std::string& q) : label(l), question(q) {}
    ~DecisionNode() { for (DecisionNode* c : children) delete c; }
    DecisionNode(const DecisionNode&) = delete;
    DecisionNode& operator=(const DecisionNode&) = delete;
};

struct DecisionRule {
    std::vector<std::string> conditions;  // up to 4 entries (Goal, Experience, Environment, Time)
    std::string templateId;
};

struct TraversalResult {
    bool found = false;
    std::string templateId;
    std::vector<const DecisionNode*> nodes;  // nodes visited (for the visualizer)
    std::vector<std::string> steps;          // readable path ("Goal = Weight Loss")
};

class DecisionTree {
public:
    enum { kLevels = 4 };
    static const char* attributeName(int level);
    static std::vector<std::string> answersFromProfile(const UserProfile& p);

    DecisionTree();
    ~DecisionTree();
    DecisionTree(const DecisionTree&) = delete;
    DecisionTree& operator=(const DecisionTree&) = delete;

    void clear();
    void insertRule(const DecisionRule& rule);  // also overwrites an existing rule
    bool searchRule(const std::vector<std::string>& conditions, std::string& templateId) const;
    bool modifyRule(const std::vector<std::string>& conditions, const std::string& newTemplateId);
    bool removeRule(const std::vector<std::string>& conditions);
    std::vector<DecisionRule> exportRules() const;

    // Traverse the tree with the user's answers (exact match first, then "*", with backtracking)
    bool recommend(const UserProfile& p, TraversalResult& out) const;

    const DecisionNode* root() const { return root_; }

private:
    DecisionNode* root_;
    bool match(const DecisionNode* n, int level, const std::vector<std::string>& ans,
               TraversalResult& out) const;
    void collect(const DecisionNode* n, std::vector<std::string>& cur,
                 std::vector<DecisionRule>& out) const;
};

}  // namespace ft
