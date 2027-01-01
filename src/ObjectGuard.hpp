#pragma once

#include <Geode/Geode.hpp>
#include <cstdio>
#include <string>

namespace objguard {

constexpr int MAX_SAFE_OBJECTS = 41000;

inline std::string formatObjectBadge(int count) {
    if (count <= 0) {
        return "Objs: ???";
    }
    if (count >= 1000) {
        char buf[32];
        std::snprintf(buf, sizeof(buf), "Objs: %.1fk", static_cast<double>(count) / 1000.0);
        return std::string(buf);
    }
    return "Objs: " + std::to_string(count);
}

inline void showMeltdownWarning(int objCount) {
    std::string body =
        "WARNING: THERMAL RUNAWAY IMMINENT\n"
        "Objects detected: " + std::to_string(objCount) + " (Max safe limit: " + std::to_string(MAX_SAFE_OBJECTS) + ")\n\n"
        "Running this level will turn your device into an involuntary space heater and summon the fan-noise demon. "
        "Launch blocked to protect your hardware.";

    geode::prelude::FLAlertLayer::create(
        "41K+ Object Safety Lock",
        body,
        "Spare My Rig"
    )->show();
}

} // namespace objguard
