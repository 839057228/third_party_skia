
#include "include/core/rs_hw_symbol.h"


void HWSymbol::InitDemo()
{
    const char FONT_TYPE_SYMBOL[] = "/system/fonts/HMSymboltest-Regular.ttf";
    sk_sp<SkTypeface> symbolTypeface = SkTypeface::MakeFromFile(FONT_TYPE_SYMBOL);
    font_.setSize(14.0f);
    font_.setTypeface(symbolTypeface);
}

void HWSymbol::Read()
{
    // 67
    std::vector<std::vector<size_t>> paths = {{0}, {1}, {2, 3}};
    GroupInfo groupInfo = {std::vector<size_t>{0, 1}, std::vector<size_t>{}};
    
    RenderGroup group1;
    group1.groupInfos_ = {groupInfo};
    group1.color_ = SColor{1, 0x00, 0x00, 0x00};

    groupInfo.layerIndexes_ = std::vector<size_t>{2};
    RenderGroup group2;
    group2.groupInfos_ = {groupInfo};
    group2.color_ = SColor{1, 0x28, 0xCD, 0x41};

    std::vector<RenderGroup> groups = {group1, group2};
    std::map<SymbolRenderingStrategy , std::vector<RenderGroup>> renderGroups;
    renderGroups.insert(std::pair(SymbolRenderingStrategy::MULTIPLE_COLOR, groups));

    groupInfo.layerIndexes_ = std::vector<size_t>{0, 1, 2};
    group1.groupInfos_ = {groupInfo};
    group1.color_ = SColor{1, 0x00, 0x00, 0x00};
    renderGroups.insert(std::pair(SymbolRenderingStrategy::SINGLE, std::vector<RenderGroup>{group1}));

    SymbolLayersGroups symbol67g = {67, paths, renderGroups};

    SymbolLayers symbol67 = {67, paths, groups};
    symbolInfo_ = symbol67;
}