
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
    RenderGroup group1 = {
        std::vector<size_t>{0, 1},
        std::vector<size_t>{},
        SColor{1, 0X00, 0X00, 0X00}
    };
    RenderGroup group2 = {
        std::vector<size_t>{2},
        std::vector<size_t>{},
        SColor{1, 0X28, 0XCD, 0X41}
    };
    std::vector<RenderGroup> groups = {group1, group2};
    SymbolLayers symbol67 = {67, paths, groups};
    symbolInfo_ = symbol67;
}