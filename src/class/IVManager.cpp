#include "IVManager.hpp"
#include <IVEvent.hpp>
#include <utility>

#if defined(__clang__) || defined(__GNUC__)
// Initializer order doesn't matter here
#pragma GCC diagnostic ignored "-Wreorder-ctor"
#endif

using namespace geode::prelude;

#define GEODE_IV_CONSTRUCT_COLOR(__col) \
    m_##__col##PressColor(Mod::get()->getSettingValue<ccColor4B>(#__col "-press-color")), \
    m_##__col##ReleaseColor(Mod::get()->getSettingValue<ccColor4B>(#__col "-release-color")), \
    m_##__col##PressListener( \
        geode::SettingChangedEventV3(Mod::get()->getID(), #__col "-press-color").listen(\
            [this](std::shared_ptr<SettingV3> setting) {\
                using SettingType = SettingTypeForValueType<ccColor4B>::SettingType;\
                m_##__col##PressColor = std::static_pointer_cast<SettingType>(setting)->getValue();\
                IVSettingEvent(SettingEventType::Color).send();\
            }\
        )\
    ), \
    m_##__col##ReleaseListener( \
        geode::SettingChangedEventV3(Mod::get()->getID(), #__col "-release-color").listen(\
            [this](std::shared_ptr<SettingV3> setting) {\
                using SettingType = SettingTypeForValueType<ccColor4B>::SettingType;\
                m_##__col##ReleaseColor = std::static_pointer_cast<SettingType>(setting)->getValue();\
                IVSettingEvent(SettingEventType::Color).send();\
            } \
        )\
    ) \

GEODE_NS_IV_BEGIN

IVManager::IVManager()
    : m_isInSetting(false)
    , GEODE_IV_CONSTRUCT_COLOR(background)
    , GEODE_IV_CONSTRUCT_COLOR(outline)
    , GEODE_IV_CONSTRUCT_COLOR(text)
    , m_settingClassic(
        Mod::get()->getSavedValue<LevelSettings>("classic", {
            .p1Transform = IVManager::getDefaultP1Transform(),
            .p2Transform = IVManager::getDefaultP2Transform()
        })
    )
    , m_settingPlatformer(
        Mod::get()->getSavedValue<LevelSettings>("platformer", {
            .p1Transform = IVManager::getDefaultP1Transform(),
            .p2Transform = IVManager::getDefaultP2Transform()
        })
    )
{}

IVManager& IVManager::get() {
    static auto inst = std::make_unique<IVManager>();

    return *inst;
}

NodeTransform IVManager::getDefaultP1Transform() {
    auto winSize = CCDirector::get()->getWinSize();
    auto maxWidth = winSize.width * 0.5f;
    auto maxHeight = winSize.height * 0.5f;

    return {
        .position = {-maxWidth * 0.5f, -maxHeight + 4.f},
        .scale = 1.f
    };
}

NodeTransform IVManager::getDefaultP2Transform() {
    auto winSize = CCDirector::get()->getWinSize();
    auto maxWidth = winSize.width * 0.5f;
    auto maxHeight = winSize.height * 0.5f;

    return {
        .position = {maxWidth * 0.5f, -maxHeight + 4.f},
        .scale = 1.f
    };
}

LevelSettings& IVManager::getLevelSettings(LevelSettingsType type) noexcept {
    switch (type) {
        case LevelSettingsType::Classic: return m_settingClassic;
        case LevelSettingsType::Platformer: return m_settingPlatformer;
        default: std::unreachable();
    }
}

$on_mod(DataSaved) {
    Mod::get()->setSavedValue("classic", IVManager::get().m_settingClassic);
    Mod::get()->setSavedValue("platformer", IVManager::get().m_settingPlatformer);
    Mod::get()->setSavedValue("version", 1);
}

$on_mod(Loaded) {
    int version = Mod::get()->getSavedValue("version", 0);
    if (version == 0 && Mod::get()->hasSavedValue("p1-display")) {
        IVManager::get().m_settingClassic.p1Transform = Mod::get()->getSavedValue<NodeTransform>("p1-display");
        IVManager::get().m_settingPlatformer.p1Transform = Mod::get()->getSavedValue<NodeTransform>("p1-display");

        IVManager::get().m_settingClassic.p2Transform = Mod::get()->getSavedValue<NodeTransform>("p2-display");
        IVManager::get().m_settingPlatformer.p2Transform = Mod::get()->getSavedValue<NodeTransform>("p2-display");

        IVManager::get().m_settingClassic.showTotalInputs = Mod::get()->getSavedValue<bool>("show-total-inputs");
        IVManager::get().m_settingPlatformer.showTotalInputs = Mod::get()->getSavedValue<bool>("show-total-inputs");

        IVManager::get().m_settingClassic.showCPS = Mod::get()->getSavedValue<bool>("show-cps");
        IVManager::get().m_settingPlatformer.showCPS = Mod::get()->getSavedValue<bool>("show-cps");

        if (Mod::get()->getSavedValue<bool>("minimal-if-non-platformer")) {
            IVManager::get().m_settingClassic.hideLeftRight = true;
            IVManager::get().m_settingPlatformer.hideLeftRight = false;
        }
    }
}

GEODE_NS_IV_END

matjson::Value matjson::Serialize<inputs_viewer::LevelSettings>::toJson(inputs_viewer::LevelSettings const& value) {
    return matjson::makeObject({
        {"p1-display", value.p1Transform},
        {"p2-display", value.p2Transform},
        {"show-total-inputs", value.showTotalInputs},
        {"show-cps", value.showCPS},
        {"hide-left-right", value.hideLeftRight}
    });
}

Result<inputs_viewer::LevelSettings> matjson::Serialize<inputs_viewer::LevelSettings>::fromJson(matjson::Value const& value) {
    GEODE_UNWRAP_INTO(auto p1Transform, value["p1-display"].as<NodeTransform>());
    GEODE_UNWRAP_INTO(auto p2Transform, value["p2-display"].as<NodeTransform>());
    GEODE_UNWRAP_INTO(auto showTotalInputs, value["show-total-inputs"].asBool());
    GEODE_UNWRAP_INTO(auto showCPS, value["show-cps"].asBool());
    GEODE_UNWRAP_INTO(auto hideLeftRight, value["hide-left-right"].asBool());

    return Ok(inputs_viewer::LevelSettings{
        .p1Transform = p1Transform,
        .p2Transform = p2Transform,
        .showTotalInputs = showTotalInputs,
        .showCPS = showCPS,
        .hideLeftRight = hideLeftRight
    });
}