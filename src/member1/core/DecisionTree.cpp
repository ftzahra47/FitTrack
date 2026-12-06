#include "DecisionTree.h"

namespace ft {

namespace {
std::vector<std::string> normalised(std::vector<std::string> c) {
    c.resize(DecisionTree::kLevels, "*");
    for (auto& s : c) if (s.empty()) s = "*";
    return c;
}
int usedLevels(const std::vector<std::string>& c) {
    int last = DecisionTree::kLevels;
    while (last > 0 && c[last - 1] == "*") --last;
    return last;
}
DecisionNode* findChild(DecisionNode* n, const std::string& label) {
    for (DecisionNode* c : n->children) if (c->label == label) return c;
    return nullptr;
}
bool removeRec(DecisionNode* n, const std::vector<std::string>& c, int idx, int last) {
    if (idx == last) {
        if (n->templateId.empty()) return false;
        n->templateId.clear();
        return true;
    }
    for (size_t i = 0; i < n->children.size(); ++i) {
        if (n->children[i]->label == c[idx]) {
            bool removed = removeRec(n->children[i], c, idx + 1, last);
            DecisionNode* ch = n->children[i];
            if (removed && ch->children.empty() && ch->templateId.empty()) {  // prune empty branch
                delete ch;
                n->children.erase(n->children.begin() + i);
            }
            return removed;
        }
    }
    return false;
}
}  // namespace

const char* DecisionTree::attributeName(int level) {
    static const char* names[kLevels] = {"Goal", "Experience", "Environment", "Session time"};
    return (level >= 0 && level < kLevels) ? names[level] : "Plan";
}

std::vector<std::string> DecisionTree::answersFromProfile(const UserProfile& p) {
    return {p.goal, p.experience, p.environment, timeBand(p.sessionMinutes)};
}

DecisionTree::DecisionTree() : root_(new DecisionNode("Start", attributeName(0))) {}
DecisionTree::~DecisionTree() { delete root_; }

void DecisionTree::clear() {
    delete root_;
    root_ = new DecisionNode("Start", attributeName(0));
}

void DecisionTree::insertRule(const DecisionRule& rule) {
    std::vector<std::string> c = normalised(rule.conditions);
    int last = usedLevels(c);
    DecisionNode* cur = root_;
    for (int i = 0; i < last; ++i) {
        DecisionNode* next = findChild(cur, c[i]);
        if (!next) {
            next = new DecisionNode(c[i], attributeName(i + 1));
            cur->children.push_back(next);
        }
        cur = next;
    }
    cur->templateId = rule.templateId;
}

bool DecisionTree::searchRule(const std::vector<std::string>& conditions, std::string& templateId) const {
    std::vector<std::string> c = normalised(conditions);
    int last = usedLevels(c);
    const DecisionNode* cur = root_;
    for (int i = 0; i < last; ++i) {
        const DecisionNode* next = nullptr;
        for (const DecisionNode* ch : cur->children) if (ch->label == c[i]) { next = ch; break; }
        if (!next) return false;
        cur = next;
    }
    if (cur->templateId.empty()) return false;
    templateId = cur->templateId;
    return true;
}

bool DecisionTree::modifyRule(const std::vector<std::string>& conditions, const std::string& newTemplateId) {
    std::string old;
    if (!searchRule(conditions, old)) return false;
    DecisionRule r; r.conditions = conditions; r.templateId = newTemplateId;
    insertRule(r);
    return true;
}

bool DecisionTree::removeRule(const std::vector<std::string>& conditions) {
    std::vector<std::string> c = normalised(conditions);
    return removeRec(root_, c, 0, usedLevels(c));
}

void DecisionTree::collect(const DecisionNode* n, std::vector<std::string>& cur,
                           std::vector<DecisionRule>& out) const {
    if (!n->templateId.empty()) {
        DecisionRule r;
        r.conditions = cur;
        r.conditions.resize(kLevels, "*");
        r.templateId = n->templateId;
        out.push_back(r);
    }
    for (const DecisionNode* c : n->children) {
        cur.push_back(c->label);
        collect(c, cur, out);
        cur.pop_back();
    }
}

std::vector<DecisionRule> DecisionTree::exportRules() const {
    std::vector<DecisionRule> out;
    std::vector<std::string> cur;
    collect(root_, cur, out);
    return out;
}

bool DecisionTree::match(const DecisionNode* n, int level, const std::vector<std::string>& ans,
                         TraversalResult& out) const {
    if (level < kLevels) {
        for (int pass = 0; pass < 2; ++pass) {  // pass 0 = exact answer, pass 1 = wildcard
            for (const DecisionNode* c : n->children) {
                bool take = (pass == 0) ? (c->label == ans[level]) : (c->label == "*");
                if (!take) continue;
                out.nodes.push_back(c);
                out.steps.push_back(std::string(attributeName(level)) + " = " +
                                    (pass == 0 ? c->label : std::string("any (rule applies to all answers)")));
                if (match(c, level + 1, ans, out)) return true;
                out.nodes.pop_back();   // backtrack
                out.steps.pop_back();
            }
        }
    }
    if (!n->templateId.empty()) {
        out.templateId = n->templateId;
        return true;
    }
    return false;
}

bool DecisionTree::recommend(const UserProfile& p, TraversalResult& out) const {
    out = TraversalResult();
    std::vector<std::string> ans = answersFromProfile(p);
    out.nodes.push_back(root_);
    out.found = match(root_, 0, ans, out);
    return out.found;
}

}  // namespace ft
