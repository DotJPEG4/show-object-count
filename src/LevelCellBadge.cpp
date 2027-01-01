#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>
#include "ObjectGuard.hpp"

using namespace geode::prelude;

class $modify(GuardLevelCell, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);

        if (!level) return;

        // Avoid duplicates if a cell gets reloaded/reused
        if (auto existing = this->getChildByIDRecursive("obj-count-badge"_spr)) {
            existing->removeFromParent();
        }

        int objCount = static_cast<int>(level->m_objectCount);

        float xPos = 120.f;
        float yPos = 18.f;
        if (auto creatorLabel = this->getChildByIDRecursive("creator-name")) {
            xPos = creatorLabel->getPositionX();
            yPos = creatorLabel->getPositionY() - 12.f;
        }

        auto label = CCLabelBMFont::create(
            objguard::formatObjectBadge(objCount).c_str(),
            "goldFont.fnt"
        );
        label->setScale(0.4f);
        label->setAnchorPoint({ 0.f, 0.5f });
        label->setPosition({ xPos, yPos });
        label->setID("obj-count-badge"_spr);

        if (objCount >= objguard::MAX_SAFE_OBJECTS) {
            label->setColor({ 255, 90, 90 });
        }

        this->addChild(label);
    }
};
