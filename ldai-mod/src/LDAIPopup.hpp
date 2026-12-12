#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include "MemoryStore.hpp"

using namespace geode::prelude;

class LDAIPopup : public geode::Popup {
protected:
    void onGenerate(CCObject*) {
        Notification::create("Level uretimi henuz baglanmadi", NotificationIcon::Info)->show();
    }

public:
    bool init() {
        if (!Popup::init(240.f, 160.f)) return false;
        this->setTitle("ldAI");

        auto count = MemoryStore::totalRecordedLevels();
        auto label = CCLabelBMFont::create(
            fmt::format("Hafizada {} level var", count).c_str(), "bigFont.fnt");
        label->setScale(0.5f);
        label->setPosition(m_size.width / 2, m_size.height / 2 + 20);
        this->addChild(label);

        auto genBtnSpr = ButtonSprite::create("Level uret");
        auto genBtn = CCMenuItemSpriteExtra::create(
            genBtnSpr, this, menu_selector(LDAIPopup::onGenerate));
        auto menu = CCMenu::create();
        menu->addChild(genBtn);
        menu->setPosition(m_size.width / 2, m_size.height / 2 - 30);
        this->addChild(menu);

        return true;
    }

    static LDAIPopup* create() {
        auto ret = new LDAIPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};
