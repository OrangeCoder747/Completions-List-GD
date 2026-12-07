#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "clist.hpp"

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto openPNG = CCSprite::create("open.png"_spr);

        if (!openPNG) {
            log::error("Could not open file 'open.png'!");
            return true;
        }
        openPNG->setScale(0.55f);

        auto sideMenu = this->getChildByID("side-menu");

        auto openButton = CCMenuItemSpriteExtra::create(
            openPNG,
            this,
            menu_selector(MyMenuLayer::onMyButton)
        );
        openButton->setID("openButton"_spr);

        sideMenu->addChild(openButton);
        sideMenu->setPosition(26, 112);

        return true;
    };
    void onMyButton(CCObject* sender) {
            auto scene = CListLayer::scene();
            CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, scene));
        }
};
