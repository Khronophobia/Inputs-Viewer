#include <Geode/modify/PauseLayer.hpp>
#include <class/IVSettingsLayer.hpp>

using namespace geode::prelude;

struct PauseLayerHook : Modify<PauseLayerHook, PauseLayer> {
    $override
    void customSetup() {
        PauseLayer::customSetup();
        if (!Mod::get()->getSettingValue<bool>("ui-setting-in-pause")) return;

        if (this->attachSettingButton()) return;

        queueInMainThread([weakSelf = WeakRef(this)] {
            auto self = weakSelf.lock();
            if (!self) return;

            if (!static_cast<PauseLayerHook*>(self.data())->attachSettingButton()) {
                log::warn("Inputs Viewer: PauseLayer right-button-menu still not found. Children:");
                for (auto child : CCArrayExt<CCNode*>(self->getChildren())) {
                    log::warn("  child '{}' ({})", child->getID(), geode::cocos::getObjectName(child));
                }
            }
        });
    }
    bool attachSettingButton() {
        auto menu = getChildByID("right-button-menu");
        if (!menu) {
            menu = getChildByIDRecursive("right-button-menu");
        }
        if (!menu) return false;
        if (menu->getChildByID("settings-btn"_spr)) return true;

        auto settingBtn = CCMenuItemSpriteExtra::create(
            CircleButtonSprite::createWithSprite("settingsIcon.png"_spr, 1.f, CircleBaseColor::Green, CircleBaseSize::Tiny),
            this, menu_selector(PauseLayerHook::onIVSetting)
        );
        settingBtn->setID("settings-btn"_spr);
        menu->addChild(settingBtn);
        menu->updateLayout();
        return true;
    }
    void onIVSetting(CCObject*) {
        auto playLayer = PlayLayer::get();
        if (playLayer && playLayer->m_levelSettings && playLayer->m_levelSettings->m_platformerMode) {
            inputs_viewer::SettingsLayer::create(inputs_viewer::LevelSettingsType::Platformer, true)->show();
        } else {
            inputs_viewer::SettingsLayer::create(inputs_viewer::LevelSettingsType::Classic, true)->show();
        }
    }
};