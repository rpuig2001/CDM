#pragma once

#include <map>
#include <mutex>
#include <string>

class PilotTobtUpdates {
public:
    bool observe(const std::string& callsign, const std::string& tobt) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto applied = applied_.find(callsign);
        if (applied != applied_.end() && applied->second == tobt) return true;
        applied_.erase(callsign);
        pending_[callsign] = tobt;
        return false;
    }

    std::map<std::string, std::string> takePending() {
        std::lock_guard<std::mutex> lock(mutex_);
        std::map<std::string, std::string> updates;
        updates.swap(pending_);
        return updates;
    }

    void applied(const std::string& callsign, const std::string& tobt) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto pending = pending_.find(callsign);
        if (pending != pending_.end()) {
            if (pending->second != tobt) return;
            pending_.erase(pending);
        }
        applied_[callsign] = tobt;
    }

    void acknowledged(const std::string& callsign, const std::string& tobt) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto applied = applied_.find(callsign);
        if (applied != applied_.end() && applied->second == tobt) applied_.erase(applied);
    }

private:
    std::mutex mutex_;
    std::map<std::string, std::string> pending_;
    std::map<std::string, std::string> applied_;
};