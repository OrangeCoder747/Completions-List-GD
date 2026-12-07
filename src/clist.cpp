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
    title->setPosition({ winSize.width / 2, winSize.height - 25.0f });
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

    auto settings = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png"),
        this,
        menu_selector(CListLayer::onSettings)
    );
    settings->setPosition({ 540.f, winSize.height - 25.f });
    menu->addChild(settings);

    auto search = TextInput::create(200.f, "Search", "bigFont.fnt");
    search->setPosition(283.f, 243.f);
    menu->addChild(search);

    auto scrollLayer = ScrollLayer::create({ 377.f, 201.f });
    scrollLayer->m_contentLayer->setLayout(ScrollLayer::createDefaultListLayout(5.f));
    for (int i = 0; i < 10; ++i) {
        auto item = CCNode::create();
        item->setContentSize({ scrollLayer->getContentWidth(), 40.f });
        auto text = CCLabelBMFont::create("Level", "bigFont.fnt");
        item->addChild(text);
        scrollLayer->m_contentLayer->addChild(item);
        item->setVisible(true);
    }
    scrollLayer->updateLayout();
    scrollLayer->setPosition(276.f, 102.f);
    scrollLayer->scrollToTop();

    auto scrollbar = Scrollbar::create(scrollLayer);
    scrollbar->setPosition({ 
        scrollLayer->getPositionX() + scrollLayer->getContentWidth() + 8.f,
        scrollLayer->getPositionY() + scrollLayer->getContentWidth() / 2.f 
    });

    auto scrollbg = CCLayerColor::create({ 255, 128, 0, 99 }, scrollLayer->getContentWidth(), scrollLayer->getContentHeight());
    bg->setPosition(scrollLayer->getPosition());

    menu->addChild(scrollLayer);
    menu->addChild(scrollbar);
    menu->addChild(scrollbg);

    this->setKeypadEnabled(true);
    return true;
}

void CListLayer::onSettings(CCObject* sender) {
    
}

void CListLayer::onBack(CCObject*) {
    CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, MenuLayer::scene(false)));
}

void CListLayer::keyBackClicked() {
    this->onBack(nullptr);
}
