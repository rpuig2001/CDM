#pragma once

#include <string>

inline bool isEligibleForBlock(bool withinControllerRange, const std::string& groundState) {
    return withinControllerRange && groundState != "DEPA";
}