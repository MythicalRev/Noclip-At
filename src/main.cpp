#include <Geode/Geode.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/binding/PlayerObject.hpp>
#include "includes/modifies/NCPlayLayer.hpp"
#include "includes/custom/NoclipDataPopup.hpp"

using namespace geode::prelude;

#include <Geode/modify/PauseLayer.hpp>
class $modify(NoclipPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto playLayer = PlayLayer::get();

        if (playLayer->m_level->isPlatformer()) return;

        auto spr = CircleButtonSprite::createWithSprite("buttonicon.png"_spr, 1.f, CircleBaseColor::Green, CircleBaseSize::Tiny);

        spr->setScale(1.2f);

        auto openKeyframes = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(NoclipPauseLayer::onButton)
        );

        auto menu = this->m_mainLayer->getChildByID("right-button-menu");
        menu->addChild(openKeyframes);
        openKeyframes->setID("openKeyframes"_spr);
        menu->updateLayout();
    }

    void onButton(CCObject* sender) {
        auto playLayer = PlayLayer::get();
        NoclipDataPopup::create(playLayer->m_level)->show();
    }
};