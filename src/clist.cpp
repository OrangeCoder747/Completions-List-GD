#include "clist.hpp"

CListLayer* CListLayer::create() {
    auto ret = new CListLayer();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

CCScene* CListLayer::scene() {
    auto scene = CCScene::create();
    scene->addChild(CListLayer::create());
    return scene;
}

bool CListLayer::init() {
    if (!CCLayer::init()) return false;
    auto winSize = CCDirector::sharedDirector()->getWinSize();

    auto bg = createLayerBG();
    this->addChild(bg, -1);

    auto title = CCLabelBMFont::create("Completions", "goldFont.fnt");
    title->setPosition({ winSize.width / 2, winSize.height - 40.0f });
    this->addChild(title);

    auto menu = CCMenu::create();
    menu->setPosition({ 0.f, 0.f });
    this->addChild(menu);

    auto back = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"),
        this,
        menu_selector(CListLayer::onBack)
    );
    back->setPosition({ 25.f, winSize.height - 25.f });
    menu->addChild(back);

    this->setKeypadEnabled(true);
    return true;
}

void CListLayer::onBack(CCObject*) {
    CCDirector::sharedDirector()->popSceneWithTransition(0.5f, PopTransition::kPopTransitionFade);
}

void CListLayer::keyBackClicked() {
    this->onBack(nullptr);
}
