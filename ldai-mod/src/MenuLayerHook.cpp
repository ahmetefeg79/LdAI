#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "LDAIPopup.hpp"

using namespace geode::prelude;

class $modify(LDAIMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto spr = CCSprite::create("icon.png"_spr);
        spr->setScale(0.9f);
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(LDAIMenuLayer::onLDAI));

        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition({0, 0});
        this->addChild(menu, 100);

        // sag-alt kose, ayarlar butonunun yaninda bos bir yer
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        btn->setPosition({winSize.width - 30.f, 30.f});

        return true;
    }

    void onLDAI(CCObject*) {
        LDAIPopup::create()->show();
    }
};
