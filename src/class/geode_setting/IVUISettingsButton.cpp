#include <Geode/loader/SettingV3.hpp>
#include <class/IVManager.hpp>
#include <class/IVSettingsLayer.hpp>

using namespace geode::prelude;

GEODE_NS_IV_BEGIN

class UISettingsButtonSettingV3 : public SettingV3 {
public:
    static Result<std::shared_ptr<SettingV3>> parse(std::string const& key, std::string const& modID, matjson::Value const& json) {
        auto res = std::make_shared<UISettingsButtonSettingV3>();
        auto root = checkJson(json, "UISettingsButton");

        res->init(key, modID, root);
        res->parseNameAndDescription(root);
        res->parseEnableIf(root);

        root.checkUnknownKeys();
        return root.ok(std::static_pointer_cast<SettingV3>(res));
    }

    bool load(matjson::Value const&) override {
        return true;
    }
    bool save(matjson::Value&) const override {
        return true;
    }

    bool isDefaultValue() const override {
        return true;
    }
    void reset() override {}

    SettingNodeV3* createNode(float width) override;
};

class UISettingsButtonSettingNodeV3 : public SettingNodeV3 {
public:
    static UISettingsButtonSettingNodeV3* create(std::shared_ptr<UISettingsButtonSettingV3> setting, float width) {
        auto ret = new (std::nothrow) UISettingsButtonSettingNodeV3();
        if (ret && ret->init(setting, width)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
    bool hasUncommittedChanges() const override {
        return false;
    }
    bool hasNonDefaultValue() const override {
        return false;
    }
protected:
    bool init(std::shared_ptr<UISettingsButtonSettingV3> setting, float width) {
        if (!SettingNodeV3::init(setting, width)) return false;

        if (IVManager::get().m_isInSetting) {
            m_disableText = CCLabelBMFont::create("Already Inside", "bigFont.fnt");
            m_disableText->setScale(0.4f);

            this->getButtonMenu()->addChild(m_disableText);
            this->getButtonMenu()->setContentWidth(80.f);
        } else {
            auto sprite = ButtonSprite::create("Open", "bigFont.fnt", "GJ_button_05.png");
            sprite->setScale(0.5f);
            m_button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(UISettingsButtonSettingNodeV3::onButton));

            m_innerMenu = CCMenu::create();
            m_innerMenu->setContentSize({60.f, 26.f});
            m_innerMenu->setLayout(RowLayout::create());
            m_innerMenu->addChild(m_button);
            m_innerMenu->updateLayout();

            this->getButtonMenu()->addChild(m_innerMenu);
            this->getButtonMenu()->setContentWidth(60.f);
        }

        this->getButtonMenu()->setLayout(RowLayout::create());
        this->getButtonMenu()->updateLayout();
        this->updateState(nullptr);
        return true;
    }
    void onEnter() override {
        SettingNodeV3::onEnter();
        queueInMainThread([weakSelf = WeakRef(this)] {
            auto self = weakSelf.lock();
            if (!self || !self->m_innerMenu) return;

            auto menu = self->m_innerMenu;

            FLAlertLayer* alert = nullptr;
            for (auto p = self->getParent(); p != nullptr; p = p->getParent()) {
                if (auto found = typeinfo_cast<FLAlertLayer*>(p)) {
                    alert = found;
                    break;
                }
            }

            if (alert && menu->getTouchPriority() >= alert->getTouchPriority()) {
                menu->setTouchPriority(alert->getTouchPriority() - 1);
            }
            menu->setEnabled(true);
            menu->setTouchEnabled(true);
        });
    }
    void onCommit() override {}
    void onResetToDefault() override {}

    void onButton(CCObject*) {
        if (auto layer = SettingsLayer::create(LevelSettingsType::Classic, false)) {
            layer->show();
        }
    }
protected:
    CCMenu* m_innerMenu{};
    CCMenuItemSpriteExtra* m_button{};
    CCLabelBMFont* m_disableText{};
};

SettingNodeV3* UISettingsButtonSettingV3::createNode(float width) {
    return UISettingsButtonSettingNodeV3::create(std::static_pointer_cast<UISettingsButtonSettingV3>(shared_from_this()), width);
}

$execute {
    (void)Mod::get()->registerCustomSettingType("ui-setting-button", &UISettingsButtonSettingV3::parse);
}

GEODE_NS_IV_END