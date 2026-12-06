// FileStorage.h - text-file persistence (replaces the SQLite database) (Member 1)
//
// data/workout_templates.txt   predefined plans (shipped with the project)
// data/decision_rules.txt      decision tree rules (shipped, editable)
// data/users/accounts.txt      username|password-hash
// data/users/<user>_profile.txt           saved profile + onboarding progress
// data/users/<user>_recommendations.txt   recommendation history
#pragma once
#include <map>
#include <string>
#include <vector>
#include "../core/DecisionTree.h"
#include "../core/Models.h"
#include "../core/Recommender.h"

namespace ft {
namespace storage {

bool init(const std::string& dataDir);
std::string normalizeUser(const std::string& name);

// accounts
bool registerUser(const std::string& user, const std::string& pass, std::string& error);
bool authenticate(const std::string& user, const std::string& pass);

// profile + onboarding progress ("step" lets the user continue later)
bool saveProfile(const std::string& user, const UserProfile& p, int step, bool complete);
bool loadProfile(const std::string& user, UserProfile& p, int& step, bool& complete);

// shipped data
bool loadTemplates(std::map<std::string, WorkoutTemplate>& out);
bool loadRules(std::vector<DecisionRule>& out);
bool saveRules(const std::vector<DecisionRule>& rules);

// recommendation history
bool appendRecommendation(const std::string& user, const Recommendation& rec, const UserProfile& p);
std::vector<std::string> loadRecommendationHistory(const std::string& user);

}  // namespace storage
}  // namespace ft
