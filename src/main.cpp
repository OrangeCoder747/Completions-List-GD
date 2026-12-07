#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "clist.hpp"

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto spr = CCSprite::create("open.png"_spr);
        spr->setScale(0.65f);
        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(MyMenuLayer::onMyButton)
        );

        auto menu = CCMenu::create();
        menu->setPosition({ 20.f, 260.f });
        menu->addChild(btn);
        this->addChild(menu);

        return true;
    }

    void onMyButton(CCObject* sender) {
        auto scene = CListLayer::scene();
        CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, scene));
    }
};
