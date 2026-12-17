#pragma once

#include <cctype>
#include <cstdio>
#include <string>

inline int slotTimeSeconds(const std::string& time) {
    if (time.size() != 4 && time.size() != 6) return -1;
    for (unsigned char character : time) {
        if (!std::isdigit(character)) return -1;
    }
    int hours = std::stoi(time.substr(0, 2));
    int minutes = std::stoi(time.substr(2, 2));
    int seconds = time.size() == 6 ? std::stoi(time.substr(4, 2)) : 0;
    if (hours >= 24 || minutes >= 60 || seconds >= 60) return -1;
    return hours * 3600 + minutes * 60 + seconds;
}

inline bool separateSlot(std::string& candidate, const std::string& existing, int separationSeconds) {
    const int secondsPerDay = 86400;
    int candidateSeconds = slotTimeSeconds(candidate);
    int existingSeconds = slotTimeSeconds(existing);
    if (candidateSeconds < 0 || existingSeconds < 0 || separationSeconds <= 0) return false;
    int difference = candidateSeconds - existingSeconds;
    if (difference < -secondsPerDay / 2) difference += secondsPerDay;
    if (difference > secondsPerDay / 2) difference -= secondsPerDay;
    if (difference <= -separationSeconds || difference >= separationSeconds) return false;

    int nextSlot = (existingSeconds + separationSeconds) % secondsPerDay;
    char formatted[7];
    std::snprintf(formatted, sizeof(formatted), "%02d%02d%02d", nextSlot / 3600,
                  (nextSlot / 60) % 60, nextSlot % 60);
    candidate = formatted;
    return true;
}