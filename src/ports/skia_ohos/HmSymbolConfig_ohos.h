/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LIB_HW_SYMBOL_CONFIG_H_
#define LIB_HW_SYMBOL_CONFIG_H_

#include <unordered_map>
#include <nlohmann/json.hpp>
#include <mutex>

#include "include/core/SkStream.h"
#include "include/core/SkString.h"
#include "include/core/SkTypes.h"
#include "include/core/HMSymbol.h"

class SK_API HmSymbolConfig_OHOS
{
public:
    static HmSymbolConfig_OHOS* GetInstance();

    SymbolLayersGroups GetSymbolLayersGroups(uint16_t glyphId);

    std::vector<std::vector<PiecewiseParameter>> GetGroupParameters(AnimationType type, uint16_t groupSum,
        uint16_t animationMode = 0, CommonSubType commonSubType = CommonSubType::DOWN);

    int ParseConfigOfHmSymbol(const char* fname, SkString fontDir);

    bool GetHmSymbolEnable();

    bool GetInit() const
    {
        return isInit_;
    }

    void SetInit(const bool init)
    {
        isInit_ = init;
    }

    void Lock()
    {
        hmSymbolMut_.lock();
    }

    void Unlock()
    {
        hmSymbolMut_.unlock();
    }

    void Clear()
    {
        hmSymbolConfig_.clear();
        animationInfos_.clear();
        isInit_ = false;
    }

private:
    HmSymbolConfig_OHOS() {}
    HmSymbolConfig_OHOS(const HmSymbolConfig_OHOS& hsc) = delete;
    HmSymbolConfig_OHOS& operator=(const HmSymbolConfig_OHOS& hsc) = delete;
    HmSymbolConfig_OHOS(const HmSymbolConfig_OHOS&& hsc) = delete;
    HmSymbolConfig_OHOS& operator=(const HmSymbolConfig_OHOS&& hsc) = delete;

    std::unordered_map<uint16_t, SymbolLayersGroups> hmSymbolConfig_;
    std::unordered_map<AnimationType, AnimationInfo> animationInfos_;
    std::mutex hmSymbolMut_;
    bool isInit_ = false;

    const uint32_t defaultColorHexLen = 9;
    const uint32_t defaultColorStrLen = 7;
    const uint32_t hexFlag = 16;
    const uint32_t twoBytesBitsLen = 16;
    const uint32_t oneByteBitsLen = 8;

    int CheckConfigFile(const char* fname, nlohmann::json& root);

    uint32_t EncodeAnimationAttribute(uint16_t groupSum, uint16_t animationMode, CommonSubType commonSubType);

    void ParseSymbolAnimations(const nlohmann::json& root,
        std::unordered_map<AnimationType, AnimationInfo>* animationInfos);
    void ParseSymbolAnimationParas(const nlohmann::json& root,
        std::map<uint32_t, AnimationPara>& animationParas);
    void ParseSymbolAnimationPara(const nlohmann::json& root, AnimationPara& animationPara);
    void ParseSymbolGroupParas(const nlohmann::json& root, std::vector<std::vector<PiecewiseParameter>>& groupParameters);
    void ParseSymbolPiecewisePara(const nlohmann::json& root, PiecewiseParameter& piecewiseParameter);
    void ParseSymbolCurveArgs(const nlohmann::json& root, std::map<std::string, float>& curveArgs);
    void ParseSymbolProperties(const nlohmann::json& root, std::map<std::string, std::vector<float>>& properties);

    void ParseSymbolLayersGrouping(const nlohmann::json& root);
    void ParseOneSymbol(const nlohmann::json& root, std::unordered_map<uint16_t, SymbolLayersGroups>* hmSymbolConfig);
    void ParseLayers(const nlohmann::json& root, std::vector<std::vector<size_t>>& layers);
    void ParseRenderModes(const nlohmann::json& root, std::map<SymbolRenderingStrategy,
        std::vector<RenderGroup>>& renderModesGroups);
    void ParseComponets(const nlohmann::json& root, std::vector<size_t>& components);
    void ParseRenderGroups(const nlohmann::json& root, std::vector<RenderGroup>& renderGroups);
    void ParseGroupIndexes(const nlohmann::json& root, std::vector<GroupInfo>& groupInfos);
    void ParseLayerOrMaskIndexes(const nlohmann::json& root, std::vector<size_t>& indexes);
    void ParseDefaultColor(const char* defaultColorStr, RenderGroup& renderGroup);
    void ParseAnimationSettings(const nlohmann::json& root, std::vector<AnimationSetting>& animationSettings);
    void ParseAnimationSetting(const nlohmann::json& root, AnimationSetting& animationSetting);
    void ParseAnimationType(const std::string& animationTypeStr, AnimationType& animationType);
    void ParseAnimationTypes(const nlohmann::json& root, std::vector<AnimationType>& animationTypes);
    void ParseGroupSettings(const nlohmann::json& root, std::vector<GroupSetting>& groupSettings);
    void ParseGroupSetting(const nlohmann::json& root, GroupSetting& groupSetting);
    void ParseSymbolCommonSubType(const char* subTypeStr, CommonSubType& commonSubType);

    void ParseOneSymbolNativeCase(const char* key, const nlohmann::json& root, SymbolLayersGroups& symbolLayersGroups,
        uint16_t& nativeGlyphId);
    void ParseOneSymbolLayerCase(const char* key, const nlohmann::json& root, SymbolLayersGroups& symbolLayersGroups);
    void ParseOneSymbolRenderCase(const char* key, const nlohmann::json& root, SymbolLayersGroups& symbolLayersGroups);
    void ParseOneSymbolAnimateCase(const char* key, const nlohmann::json& root, SymbolLayersGroups& symbolLayersGroups);
};

#endif