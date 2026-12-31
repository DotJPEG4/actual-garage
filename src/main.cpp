#include <Geode/Geode.hpp>
#include <Geode/modify/GJGarageLayer.hpp>

using namespace geode::prelude;

class $modify(ActualGarageLayer, GJGarageLayer) {
    bool init() {
        if (!GJGarageLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Create a dark garage-door panel covering the layer at start
        auto doorPanel = CCLayerColor::create(ccc4(32, 35, 42, 245), winSize.width, winSize.height);
        doorPanel->setID("actual-garage-door"_spr);
        doorPanel->setPosition({0.f, 0.f});

        // Add a simple horizontal trim bar near the bottom edge so it reads like a door
        auto bottomTrim = CCLayerColor::create(ccc4(70, 76, 88, 255), winSize.width, 8.f);
        bottomTrim->setPosition({0.f, 0.f});
        doorPanel->addChild(bottomTrim);

        // Place above standard Garage contents so it slides up and out of the way
        this->addChild(doorPanel, 100);

        auto moveUp = CCMoveBy::create(0.65f, {0.f, winSize.height + 16.f});
        auto easedMove = CCEaseSineInOut::create(moveUp);
        auto cleanup = CCCallFuncN::create(this, callfuncN_selector(ActualGarageLayer::onGarageDoorOpened));

        doorPanel->runAction(CCSequence::create(easedMove, cleanup, nullptr));

        return true;
    }

    void onGarageDoorOpened(CCNode* sender) {
        if (sender) {
            sender->removeFromParentAndCleanup(true);
        }
    }
};
