
#ifndef LIB_RS_SRC_HM_SYMBOL_H_
#define LIB_RS_SRC_HM_SYMBOL_H_
#include <iostream>
#include <vector>
#include <string>
#include <map>

#include "third_party/skia/include/core/SkCanvas.h"
#include "third_party/skia/include/core/SkFont.h"
#include "third_party/skia/include/core/SkFontMetrics.h"
#include "third_party/skia/include/core/SkMaskFilter.h"
#include "third_party/skia/include/core/SkPaint.h"
#include "third_party/skia/include/core/SkTextBlob.h"
#include "third_party/skia/include/core/SkTypeface.h"
#include "third_party/skia/include/core/SkTypes.h"
#include "third_party/skia/include/core/SkPaint.h"
#include "third_party/skia/include/pathops/SkPathOps.h"
#include "third_party/skia/include/effects/SkDashPathEffect.h"
#include "third_party/skia/include/effects/SkDiscretePathEffect.h"

enum AnimationType {
    INVALID_ANIMATION_TYPE = 0,
    SCALE_EFFECT = 1,
    VARIABLE_COLOR = 2,
};

enum AnimationSubType {
    INVALID_ANIMATION_SUB_TYPE = 0,
    UNIT = 1,
    VARIABLE_3_GROUP = 2,
    VARIABLE_4_GROUP = 3,
};

enum CurveType {
    INVALID_CURVE_TYPE = 0,
    SPRING = 1,
    LINEAR = 2,
};

using PiecewiseParameter = struct PiecewiseParameter
{
    CurveType curveType_;
    std::map<std::string, double_t> curveArgs_;
    uint32_t duration_;
    uint32_t delay_;
    std::map<std::string, std::vector<double_t>> properties_;
};

using AnimationPara = struct AnimationPara
{
    uint32_t animationMode_;
    AnimationSubType subType_;
    std::vector<std::vector<PiecewiseParameter>> groupParameters_;
};

using AnimationInfo = struct AnimationInfo
{
    AnimationType animationType_;
    std::vector<AnimationPara> animationParas_;
};

using SColor = struct SColor {
    float a_ = 1;
    U8CPU r_ = 0;
    U8CPU g_ = 0;
    U8CPU b_ = 0;
};

using GroupInfo = struct GroupInfo {
    std::vector<size_t> layerIndexes_;
    std::vector<size_t> maskIndexes_;
};

using GroupSetting = struct GroupSetting
{
    std::vector<GroupInfo> groupInfos_;
    uint32_t animationIndex_;
};

using AnimationSetting = struct AnimationSetting
{
    AnimationType animationType_;
    AnimationSubType animationSubType_;
    uint32_t animationMode_;
    std::vector<GroupSetting> groupSettings_;
};

using RenderGroup = struct RenderGroup {
    std::vector<GroupInfo> groupInfos_;
    SColor color_;
};

using SymbolLayers = struct SymbolLayers {
    uint32_t symbolGlyphId_;
    std::vector<std::vector<size_t>> layers_;
    std::vector<RenderGroup> renderGroups_;
};

enum SymbolRenderingStrategy {
    INVALID_RENDERING_STRATEGY = 0,
    SINGLE = 1,
    MULTIPLE_COLOR = 2,
    MULTIPLE_OPACITY = 3,
};

enum EffectStrategy {
    INVALID_EFFECT_STRATEGY = 0,
    NONE = 1,
    SCALE = 2,
    HIERARCHICAL = 3,
};

using SymbolLayersGroups = struct SymbolLayersGroups {
    uint32_t symbolGlyphId_;
    std::vector<std::vector<size_t>> layers_;
    std::map<SymbolRenderingStrategy, std::vector<RenderGroup>> renderModeGroups_;
    std::vector<AnimationSetting> animationSettings_;
};

class SK_API HMSymbolData
{
public:
    SymbolLayers symbolInfo_;
    SkPath path_;
};

class SK_API HMSymbol
{
public:
    HMSymbol(){};

    ~HMSymbol(){};

    static void PathOutlineDecompose(const SkPath& path, std::vector<SkPath>& paths)
    {
        SkPath::RawIter iter = SkPath::RawIter(path);
        SkPoint pts[4]; // the 4 is number of points
        SkPath::Verb verb;
        SkPath path_stemp;
        while ((verb = iter.next(pts)) != SkPath::kDone_Verb) {
            switch (verb) {
                case SkPath::kMove_Verb:
                    if (!path_stemp.isEmpty()) {
                        paths.push_back(path_stemp);
                    }
                    path_stemp.reset();
                    path_stemp.moveTo(pts[0]); // the 0 is first point
                    break;
                case SkPath::kLine_Verb:
                    path_stemp.lineTo(pts[1]); // the 1 is second point
                    break;
                case SkPath::kQuad_Verb:
                    path_stemp.quadTo(pts[1], pts[2]); // the 1 and 2 is second and third point
                    break;
                case SkPath::kCubic_Verb:
                    path_stemp.cubicTo(pts[1], pts[2], pts[3]); // the 1, 2 and 3 if the second, third and fourth point
                    break;
                case SkPath::kConic_Verb:
                    path_stemp.conicTo(pts[1], pts[2], iter.conicWeight()); // the 1 and 2 is second and third point
                    break;
                case SkPath::kClose_Verb:
                    path_stemp.close();
                    break;
                case SkPath::kDone_Verb:
                    if (!path_stemp.isEmpty()) {
                        paths.push_back(path_stemp);
                    }
                    path_stemp.reset();
                    SkUNREACHABLE;
                default:
                    break;
            }
        }
        if (!path_stemp.isEmpty()) {
            paths.push_back(path_stemp);
        }
    }

    static void MultilayerPath(const std::vector<std::vector<size_t>>& multMap,
        const std::vector<SkPath>& paths, std::vector<SkPath>& multPaths)
    {
        if (multMap.empty()) {
            SkPath path;
            for (size_t i = 0; i < paths.size(); i++) {
                path.addPath(paths[i]);
            }
            multPaths.push_back(path);
            return;
        }

        for (size_t i = 0; i < multMap.size(); i++) {
            SkPath path;
            for (size_t j = 0; j < multMap[i].size(); j++) {
                if (multMap[i][j] < paths.size()) {
                    path.addPath(paths[multMap[i][j]]);
                }
            }
            multPaths.push_back(path);
        }
    }

    void InitDemo();
    void Read();

    void SetFontSize(float size) {
        font_.setSize(size);
    }

    HMSymbolData GetSymbolData() const {
        HMSymbolData data;
        data.symbolInfo_ = symbolInfo_;
        font_.getPath(symbolInfo_.symbolGlyphId_, &data.path_);
        return data;
    }

private:

    SymbolLayers symbolInfo_;
    SkFont font_;
};

#endif