#include "Recommender.h"
#include <ctime>

namespace ft {

namespace {
const char* kDefaultTemplateId = "T12";

std::string goalPhrase(const std::string& g) {
    if (g == "Weight Loss") return "lose weight";
    if (g == "Muscle Gain") return "build muscle";
    return "maintain your fitness";
}
}  // namespace

Recommendation buildRecommendation(const DecisionTree& tree,
                                   const std::map<std::string, WorkoutTemplate>& templates,
                                   const UserProfile& p) {
    Recommendation rec;
    TraversalResult tr;
    bool found = tree.recommend(p, tr);
    std::string id = found ? tr.templateId : kDefaultTemplateId;
    rec.usedDefault = !found;
    rec.path = tr.steps;
    rec.pathNodes = tr.nodes;

    auto it = templates.find(id);
    if (it == templates.end() && !templates.empty()) it = templates.begin();
    if (it != templates.end()) rec.plan = it->second;
    else { rec.plan.id = id; rec.plan.name = "No template found"; }

    rec.reason = "You want to " + goalPhrase(p.goal) + ", you are " + toLower(p.experience) +
                 " level, you train " + (p.environment == "Home" ? "at home" : "at the gym") +
                 " and have about " + str(p.sessionMinutes) +
                 " minutes per session. This plan matches those answers.";

    // --- personalisation notes ---
    int days = p.dayCount();
    int sessions = days > 0 ? std::min(rec.plan.sessionsPerWeek, days) : rec.plan.sessionsPerWeek;
    std::string dayList;
    int shown = 0;
    for (int i = 0; i < 7 && shown < sessions; ++i)
        if (p.days[i]) { dayList += (shown ? ", " : "") + std::string(dayName(i)); ++shown; }
    rec.notes.push_back("Train " + str(sessions) + " time(s) per week" +
                        (dayList.empty() ? "." : " (" + dayList + "). Use your other days for rest."));
    if (p.sessionMinutes <= 20)
        rec.notes.push_back("Short sessions: keep rests under 45 seconds to stay efficient.");
    if (p.preference != "Mixed workouts" && !p.preference.empty())
        rec.notes.push_back("You prefer " + toLower(p.preference) + ": finish each session with 10 minutes of it.");
    if (p.limitation != "None" && !p.limitation.empty())
        rec.notes.push_back("Limitation noted (" + toLower(p.limitation) +
                            "): swap heavy or high-impact moves for gentler versions. "
                            "FitTrack does not diagnose conditions - ask a professional if unsure.");

    std::time_t t = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof buf, "%Y-%m-%d %H:%M", std::localtime(&t));
    rec.timestamp = buf;
    return rec;
}

}  // namespace ft
