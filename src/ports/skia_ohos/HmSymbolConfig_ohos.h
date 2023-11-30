#include <unordered_map>
#include "include/core/SkTypes.h"
#include "include/core/rs_hm_symbol.h"

class SK_API HmSymbolConfig_OHOS
{
public:
    static HmSymbolConfig_OHOS* getInstance();

    std::unordered_map<uint32_t, SymbolLayersGroups>* getHmSymbolConfig();

    std::vector<AnimationInfo>* getCommonAnimationInfos();

    std::vector<AnimationInfo>* getSpecialAnimationInfos();

    SymbolLayersGroups* getSymbolLayersGroups(uint32_t glyphId);
private:
    std::unordered_map<uint32_t, SymbolLayersGroups> hmSymbolConfig_;
    std::vector<AnimationInfo> commonAnimationInfos_;
    std::vector<AnimationInfo> specialAnimationInfos_;
};