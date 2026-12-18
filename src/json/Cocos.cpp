#include "Cocos.hpp"

using namespace geode::prelude;

// CCPoint

matjson::Value matjson::Serialize<CCPoint>::toJson(CCPoint const& value) {
    return std::vector<matjson::Value>{value.x, value.y};
}

geode::Result<cocos2d::CCPoint> matjson::Serialize<CCPoint>::fromJson(matjson::Value const& value) {
    if (value.isObject()) {
        if (value.contains("x") && value.contains("y")) {
            GEODE_UNWRAP_INTO(auto x, value["x"].as<float>());
            GEODE_UNWRAP_INTO(auto y, value["y"].as<float>());
            return Ok(CCPoint{x, y});
        }
        return Err("Expected object to have \"x\" and \"y\" field");
    } else if (value.isArray()) {
        GEODE_UNWRAP_INTO(auto const& arr, value.asArray());
        if (arr.size() < 2) return Err("Expected array to have 2 elements");

        GEODE_UNWRAP_INTO(auto x, value[0].as<float>());
        GEODE_UNWRAP_INTO(auto y, value[1].as<float>());
        return Ok(CCPoint{x, y});
    }

    return Err("Expected json to be an object or an array");
}