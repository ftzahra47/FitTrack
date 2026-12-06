// Models.h - plain data structures shared by every part of FitTrack (Member 1)
#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cstdio>

namespace ft {

inline std::string str(int v) {
    char buf[24];
    sprintf(buf, "%d", v);
    return buf;
}

inline const char* dayName(int i) {
    static const char* names[7] = {"Monday", "Tuesday", "Wednesday", "Thursday",
                                   "Friday", "Saturday", "Sunday"};
    return names[i];
}

inline std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return s;
}

// Everything the onboarding collects. These fields are the decision tree's input.
struct UserProfile {
    int age = 0;
    double heightCm = 0;
    double weightKg = 0;
    std::string gender = "Not specified";
    std::string goal;         // Weight Loss | Muscle Gain | Maintenance
    std::string experience;   // Beginner | Intermediate | Advanced
    std::string environment;  // Home | Gym
    bool days[7];             // preferred workout days (Mon..Sun)
    int sessionMinutes = 0;   // time available per session
    std::string preference;   // Cardio, Strength training, ...
    std::string limitation;   // None, Knee or lower body, ...

    UserProfile() { for (int i = 0; i < 7; ++i) days[i] = false; }

    int dayCount() const {
        int n = 0;
        for (int i = 0; i < 7; ++i) if (days[i]) ++n;
        return n;
    }
    bool isComplete() const {
        return age > 0 && heightCm > 0 && weightKg > 0 && !goal.empty() && !experience.empty() &&
               !environment.empty() && dayCount() > 0 && sessionMinutes > 0 &&
               !preference.empty() && !limitation.empty();
    }
};

// Session length -> decision tree value
inline std::string timeBand(int minutes) {
    if (minutes <= 0) return "";
    if (minutes <= 30) return "Short";
    if (minutes <= 45) return "Medium";
    return "Long";
}

// A predefined plan loaded from data/workout_templates.txt
struct WorkoutTemplate {
    std::string id, name, description;
    int sessionsPerWeek = 3;
    std::vector<std::string> exercises;
};

}  // namespace ft
