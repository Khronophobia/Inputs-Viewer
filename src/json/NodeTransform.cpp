#include "NodeTransform.hpp"
#include "Cocos.hpp" // IWYU pragma: keep

using namespace geode::prelude;

void NodeTransform::applyTransform(CCNode* node) const {
    node->setPosition(position);
    node->setScale(scale);
    node->setVisible(isVisible);
}

void NodeTransform::setValues(CCNode* node) {
    position = node->getPosition();
    scale = node->getScale();
    isVisible = node->isVisible();
}

matjson::Value matjson::Serialize<NodeTransform>::toJson(NodeTransform const& value) {
    return matjson::makeObject({
        {"position", value.position},
        {"scale", value.scale},
        {"visible", value.isVisible}
    });
}

Result<NodeTransform> matjson::Serialize<NodeTransform>::fromJson(matjson::Value const& value) {
    GEODE_UNWRAP_INTO(auto position, value["position"].as<CCPoint>());
    GEODE_UNWRAP_INTO(auto scale, value["scale"].as<float>());
    GEODE_UNWRAP_INTO(auto isVisible, value["visible"].asBool());

    return Ok(NodeTransform{
        .position = position,
        .scale = scale,
        .isVisible = isVisible
    });
}