#include "GJBaseGameLayer.hpp"
#include "IVEvent.hpp"

using namespace geode::prelude;

$override
void GJBaseGameLayerHook::resetLevelVariables() {
    GJBaseGameLayer::resetLevelVariables();
    if (m_fields->m_ivLayer) {
        m_fields->m_ivLayer->releaseAllButtons();
        if (Mod::get()->getSettingValue<bool>("reset-inputs-per-attempt")) {
            m_fields->m_ivLayer->resetTotalInputs();
        }
    }
}

void GJBaseGameLayerHook::ensureIVLayer() {
    if (m_fields->m_ivLayer) return;
    if (!m_uiLayer) {
        log::warn("Inputs Viewer: m_uiLayer is null, cannot attach overlay yet");
        return;
    }

    bool isPlatformer = m_isPlatformer || (m_levelSettings && m_levelSettings->m_platformerMode);
    if (isPlatformer) {
        m_fields->m_ivLayer = inputs_viewer::InputsViewLayer::create(inputs_viewer::LevelSettingsType::Platformer);
    } else {
        m_fields->m_ivLayer = inputs_viewer::InputsViewLayer::create(inputs_viewer::LevelSettingsType::Classic);
    }
    m_fields->m_ivLayer->setPosition(CCDirector::get()->getWinSize() * 0.5f);
    m_uiLayer->addChild(m_fields->m_ivLayer, 100);
}

$override
void GJBaseGameLayerHook::setupLevelStart(LevelSettingsObject* levelSettings) {
    GJBaseGameLayer::setupLevelStart(levelSettings);
    this->ensureIVLayer();
}

/*
    I would have used `GJBaseGameLayer::updateTimeWarp, which only gets called when the TimeWarp itself changes instead of being called every frame`,
    but it doesn't work properly when you die and the level restarts
*/
$override
void GJBaseGameLayerHook::applyTimeWarp(float timeWarp) {
    GJBaseGameLayer::applyTimeWarp(timeWarp);
    if (m_fields->m_currentTimeWarp != timeWarp) {
        m_fields->m_currentTimeWarp = timeWarp;
        inputs_viewer::TimeWarpEvent().send(timeWarp);
        geode::log::debug("updated timewarp to {}", timeWarp);
    }
}
