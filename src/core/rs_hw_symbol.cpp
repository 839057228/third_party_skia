
#include "include/core/rs_hw_symbol.h"


void HWSymbol::InitDemo()
{
    const char FONT_TYPE_SYMBOL[] = "/system/fonts/HWSymboltest-Regular.ttf";
    sk_sp<SkTypeface> symbolTypeface = SkTypeface::MakeFromFile(FONT_TYPE_SYMBOL);
    font_.setSize(14.0f);
    font_.setTypeface(symbolTypeface);
}

void Read()
{
    // 67
    std::vector<std::vector<size_t>> paths = {{0}, {1}, {2, 3}};
    RenderGruop group1 = {
        std::vector<size_t>{0, 1},
        std::vector<size_t>{},
        SCorlor{1, 0X00, 0X00, 0X00}
    };
    RenderGruop group2 = {
        std::vector<size_t>{2},
        std::vector<size_t>{},
        SCorlor{1, 0X28, 0XCD, 0X41}
    };
    std::vector<RenderGruop> groups = {group1, group2};
    SymbolLayers symbol67 = {67, paths, groups};
    symbolInfo_ = symbol67;
}