// Diary data and text formatting, no game code, so it can be tested on its own.
#pragma once
#include <algorithm>
#include <cstdint>
#include <ctime>
#include <string>
#include <vector>

namespace diary {

struct Entry {
    int id = 0;
    std::string name;
    std::string creator;
    int face = 6;           // difficulty number used by GJDifficultySprite
    int attempts = 0;
    int64_t date = 0;       // unix time, 0 = beaten before the mod was installed
    double seconds = 0;     // time played, 0 = unknown
    bool partial = false;   // was played before the mod started counting
};

enum class Sort { Newest, Hardest, Attempts, Time };

// Easy, medium, hard, insane, extreme from the game's face numbers
inline int rank(int face) {
    switch (face) {
        case 7: return 1;
        case 8: return 2;
        case 6: return 3;
        case 9: return 4;
        case 10: return 5;
        default: return 0;
    }
}

inline int faceFor(int demonDifficulty) {
    switch (demonDifficulty) {
        case 3: return 7;
        case 4: return 8;
        case 5: return 9;
        case 6: return 10;
        default: return 6;
    }
}

inline void sort(std::vector<Entry>& list, Sort by) {
    std::stable_sort(list.begin(), list.end(), [by](Entry const& a, Entry const& b) {
        switch (by) {
            case Sort::Hardest:
                if (rank(a.face) != rank(b.face)) return rank(a.face) > rank(b.face);
                break;
            case Sort::Attempts:
                if (a.attempts != b.attempts) return a.attempts > b.attempts;
                break;
            case Sort::Time:
                if (a.seconds != b.seconds) return a.seconds > b.seconds;
                break;
            default: break;
        }
        return a.date > b.date;
    });
}

// The game may or may not have added this session's attempts to the total yet
inline int totalAttempts(int before, int saved, int session) {
    return saved > before ? saved : before + std::max(session, 1);
}

inline std::string number(int64_t value) {
    auto text = std::to_string(value);
    for (int at = static_cast<int>(text.size()) - 3; at > 0; at -= 3) text.insert(at, ",");
    return text;
}

inline std::string duration(double seconds) {
    auto total = static_cast<int64_t>(seconds);
    if (total <= 0) return "?";
    if (total < 60) return std::to_string(total) + "s";
    auto minutes = total / 60;
    if (minutes < 60) return std::to_string(minutes) + "m";
    return number(minutes / 60) + "h " + std::to_string(minutes % 60) + "m";
}

inline std::string date(int64_t time, std::string const& format) {
    if (time <= 0) return "Before the diary";
    auto raw = static_cast<std::time_t>(time);
    auto local = std::localtime(&raw);
    if (!local) return "?";
    char const* pattern = "%d/%m/%Y";
    if (format == "12/31/2026") pattern = "%m/%d/%Y";
    else if (format == "2026-12-31") pattern = "%Y-%m-%d";
    char text[32];
    std::strftime(text, sizeof(text), pattern, local);
    return text;
}

}
