#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include "ObjectGuard.hpp"

using namespace geode::prelude;

class $modify(GuardLevelInfoLayer, LevelInfoLayer) {
    void onPlay(CCObject* sender) {
        int objCount = m_level ? static_cast<int>(m_level->m_objectCount) : 0;

        if (objCount >= objguard::MAX_SAFE_OBJECTS) {
            objguard::showMeltdownWarning(objCount);
            return;
        }

        LevelInfoLayer::onPlay(sender);
    }
};
