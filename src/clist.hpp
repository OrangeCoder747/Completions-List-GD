#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class CListLayer : public cocos2d::CCLayer {
protected:
    bool init() override;
    void keyBackClicked() override;
    void onBack(CCObject*);
    void onSettings(CCObject* sender);
public:
    static CListLayer* create();
    static cocos2d::CCScene* scene();
};
