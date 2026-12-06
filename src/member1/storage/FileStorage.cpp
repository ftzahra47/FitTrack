#include "FileStorage.h"
#include <cstdio>
#include <cstdlib>
#include <windows.h>
#include <fstream>

namespace ft {
namespace storage {

static std::string g_dir;

static std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)s[a])) ++a;
    while (b > a && std::isspace((unsigned char)s[b - 1])) --b;
    return s.substr(a, b - a);
}

static std::vector<std::string> split(const std::string& s, char d) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == d) { out.push_back(cur); cur.clear(); }
        else cur += c;
    }
    out.push_back(cur);
    return out;
}

static std::vector<std::string> readLines(const std::string& path) {
    std::vector<std::string> lines;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (!line.empty() && line[0] != '#') lines.push_back(line);
    }
    return lines;
}

std::string normalizeUser(const std::string& name) { return toLower(trim(name)); }

static bool validName(const std::string& n) {
    if (n.size() < 3 || n.size() > 20) return false;
    for (char c : n) if (!std::isalnum((unsigned char)c) && c != '_') return false;
    return true;
}

// Simple 64-bit FNV-1a hash. Fine for a university project, NOT secure for real apps.
static std::string hashPassword(const std::string& user, const std::string& pass) {
    unsigned long long h = 1469598103934665603ULL;
    for (unsigned char c : user + ":" + pass) { h ^= c; h *= 1099511628211ULL; }
    char buf[32];
    std::snprintf(buf, sizeof buf, "%016llx", h);
    return buf;
}

static std::string userFile(const std::string& user, const std::string& suffix) {
    return g_dir + "/users/" + user + suffix;
}

bool init(const std::string& dataDir) {
    g_dir = dataDir;
    CreateDirectoryA(g_dir.c_str(), nullptr);  // ok if it already exists
    CreateDirectoryA((g_dir + "/users").c_str(), nullptr);
    return true;
}

bool registerUser(const std::string& rawUser, const std::string& pass, std::string& error) {
    std::string user = normalizeUser(rawUser);
    if (!validName(user)) { error = "Username must be 3-20 letters, numbers or underscores."; return false; }
    if (pass.size() < 4) { error = "Password must be at least 4 characters."; return false; }
    for (const std::string& l : readLines(g_dir + "/users/accounts.txt"))
        if (split(l, '|')[0] == user) { error = "That username is already taken."; return false; }
    std::ofstream out(g_dir + "/users/accounts.txt", std::ios::app);
    if (!out) { error = "Could not write to the data folder."; return false; }
    out << user << "|" << hashPassword(user, pass) << "\n";
    return true;
}

bool authenticate(const std::string& rawUser, const std::string& pass) {
    std::string user = normalizeUser(rawUser);
    for (const std::string& l : readLines(g_dir + "/users/accounts.txt")) {
        std::vector<std::string> p = split(l, '|');
        if (p.size() >= 2 && p[0] == user) return p[1] == hashPassword(user, pass);
    }
    return false;
}

bool saveProfile(const std::string& rawUser, const UserProfile& p, int step, bool complete) {
    std::ofstream out(userFile(normalizeUser(rawUser), "_profile.txt"));
    if (!out) return false;
    std::string days;
    for (int i = 0; i < 7; ++i) days += p.days[i] ? '1' : '0';
    out << "age=" << p.age << "\nheight=" << p.heightCm << "\nweight=" << p.weightKg
        << "\ngender=" << p.gender << "\ngoal=" << p.goal << "\nexperience=" << p.experience
        << "\nenvironment=" << p.environment << "\ndays=" << days
        << "\nminutes=" << p.sessionMinutes << "\npreference=" << p.preference
        << "\nlimitation=" << p.limitation << "\nstep=" << step
        << "\ncomplete=" << (complete ? 1 : 0) << "\n";
    return true;
}

bool loadProfile(const std::string& rawUser, UserProfile& p, int& step, bool& complete) {
    std::ifstream in(userFile(normalizeUser(rawUser), "_profile.txt"));
    p = UserProfile();
    step = 0;
    complete = false;
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = line.substr(0, eq), v = line.substr(eq + 1);
        if (k == "age") p.age = std::atoi(v.c_str());
        else if (k == "height") p.heightCm = std::atof(v.c_str());
        else if (k == "weight") p.weightKg = std::atof(v.c_str());
        else if (k == "gender") p.gender = v;
        else if (k == "goal") p.goal = v;
        else if (k == "experience") p.experience = v;
        else if (k == "environment") p.environment = v;
        else if (k == "days") { for (int i = 0; i < 7 && i < (int)v.size(); ++i) p.days[i] = (v[i] == '1'); }
        else if (k == "minutes") p.sessionMinutes = std::atoi(v.c_str());
        else if (k == "preference") p.preference = v;
        else if (k == "limitation") p.limitation = v;
        else if (k == "step") step = std::atoi(v.c_str());
        else if (k == "complete") complete = (v == "1");
    }
    return true;
}

bool loadTemplates(std::map<std::string, WorkoutTemplate>& out) {
    out.clear();
    // id|name|description|sessions per week|exercise;exercise;...
    for (const std::string& l : readLines(g_dir + "/workout_templates.txt")) {
        std::vector<std::string> p = split(l, '|');
        if (p.size() < 5) continue;
        WorkoutTemplate t;
        t.id = p[0]; t.name = p[1]; t.description = p[2];
        t.sessionsPerWeek = std::atoi(p[3].c_str());
        t.exercises = split(p[4], ';');
        out[t.id] = t;
    }
    return !out.empty();
}

bool loadRules(std::vector<DecisionRule>& out) {
    out.clear();
    // Goal|Experience|Environment|Session time|TemplateId   ("*" = any)
    for (const std::string& l : readLines(g_dir + "/decision_rules.txt")) {
        std::vector<std::string> p = split(l, '|');
        if (p.size() < 5) continue;
        DecisionRule r;
        r.conditions = {p[0], p[1], p[2], p[3]};
        r.templateId = p[4];
        out.push_back(r);
    }
    return !out.empty();
}

bool saveRules(const std::vector<DecisionRule>& rules) {
    std::ofstream out(g_dir + "/decision_rules.txt");
    if (!out) return false;
    out << "# Goal|Experience|Environment|Session time|TemplateId  (* = any)\n";
    for (const DecisionRule& r : rules) {
        for (int i = 0; i < DecisionTree::kLevels; ++i)
            out << (i < (int)r.conditions.size() ? r.conditions[i] : std::string("*")) << "|";
        out << r.templateId << "\n";
    }
    return true;
}

bool appendRecommendation(const std::string& rawUser, const Recommendation& rec, const UserProfile& p) {
    std::ofstream out(userFile(normalizeUser(rawUser), "_recommendations.txt"), std::ios::app);
    if (!out) return false;
    out << rec.timestamp << "|" << rec.plan.id << "|" << rec.plan.name << "|" << p.goal << "|"
        << p.experience << "|" << p.environment << "\n";
    return true;
}

std::vector<std::string> loadRecommendationHistory(const std::string& rawUser) {
    return readLines(userFile(normalizeUser(rawUser), "_recommendations.txt"));
}

}  // namespace storage
}  // namespace ft
