/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: HPS Effect type
 * create: 2025/06/24
 */

#ifndef SkHpsEffectTypes_DEFINED
#define SkHpsEffectTypes_DEFINED

#include <memory>
#include <unordered_map>
#include <vector>

#include "include/core/SkRect.h"
#include "include/core/SkScalar.h"
#include "include/core/SkTypes.h"
#include "include/gpu/GrTypes.h"

// for huawei hps effect
typedef enum SkHpsEffect{
    BLUR,
    GREY,
    AIBAR,
    STRETCH,
    LINEAR_GRADIENT_BLUR,
    MESA,
}SkHpsEffect;

class SkHpsArg {
public:
    SkRect srcRect;
    SkRect dstRect;
    int hpsImageEffect;
    SkHpsArg(const SkRect& srcRect, const SkRect& dstRect)
    {
        this->srcRect = srcRect;
        this->dstRect = dstRect;
    }
    virtual ~SkHpsArg() = default;
    virtual SkHpsEffect GetEffectType() = 0;
};

class SkGreyArg : public SkHpsArg {
public:
    float greyCoefLow { 1E-6 };
    float greyCoefHigh { 1E-6 };
    SkGreyArg(const SkRect& srcRect, const SkRect& dstRect float greyCoefLow,
        float greyCoefHigh) : SkHpsArg(srcRect, dstRect)
    {
        this->greyCoefLow = greyCoefLow;
        this->greyCoefHigh = greyCoefHigh;
    }
    SkHpsEffect GetEffectType()
    {
        return SkHpsEffect::GRAY;
    }
};

class SkMesaArg : public SkHpsArg {
public:
    SkScalar sigma { 1E-6 };
    float greyCoefLow { 1E-6 };
    float greyCoefHigh { 1E-6 };
    float offsetX { 1E-6 };
    float offsetY { 1E-6 };
    float offsetZ { 1E-6 };
    float offsetW { 1E-6 };
    int tileMode { 0 };
    float width { 1E-6 };
    float height { 1E-6 };
    SkMesaArg(const SkRect& s, const SkRect& d const SkScalar& sgm,
        float gcl, float gch, float offX, float offY, float offZ, float offW,
        int tMode, float w, float h)
        : SkHpsArg(s, d), sigma(sgm), greyCoefLow(gcl), greyCoefHigh(gch), offsetX(offX),
        offsetY(offY), offsetZ(offZ), offsetW(offW), tileMode(tMode), width(w), height(h) {}
    SkHpsEffect GetEffectType()
    {
        return SkHpsEffect::MESA;
    }
};

class SkAiBarArg : public SkHpsArg {
public:
    float low { 1E-6 };
    float high { 1E-6 };
    float threshold { 1E-6 };
    float opacity { 1E-6 };
    float saturation { 1E-6 };
    SkAiBarArg(const SkRect& srcRect, const SkRect& dstRect float low, float high, float threshold,
        float opacity, float saturation) : SkHpsArg(srcRect, dstRect)
    {
        this->low = low;
        this->high = high;
        this->threshold = threshold;
        this->opacity = opacity;
        this->saturation = saturation;
    }
    SkHpsEffect GetEffectType()
    {
        return SkHpsEffect::AIBAR;
    }
};

class SkStretchArg : public SkHpsArg {
public:
    float offsetX { 1E-6 };
    float offsetY { 1E-6 };
    float offsetZ { 1E-6 };
    float offsetW { 1E-6 };
    int tileMode { 0 };
    float width { 1E-6 };
    float height { 1E-6 };
    SkStretchArg(const SkRect& srcRect, const SkRect& dstRect float offsetX, float offsetY, float offsetZ,
        float offsetW, int tileMode, float width, float height) : SkHpsArg(srcRect, dstRect)
    {
        this->offsetX = offsetX;
        this->offsetY = offsetY;
        this->offsetZ = offsetZ;
        this->offsetW = offsetW;
        this->tileMode = tileMode;
        this->width = width;
        this->height = height;
    }
    SkHpsEffect GetEffectType()
    {
        return SkHpsEffect::STRETCH;
    }
};

class SkGradientBlurArg : public SkHpsArg {
public:
    SkScalar blurRadius { 1E-6 };
    std::shared_ptr<std::vector<float>> fractionStops;
    unint32_t fractionStopsCount { 0 };
    int direction { 0 };
    float geoWidth { 1E-6 };
    float geoHeight { 1E-6 };
    std::array<float, 9> mat;
    SkGradientBlurArg(const SkRect& srcRect, const SkRect& dstRect SkScalar& sgm,
        std::shared_ptr<std::vector<float>> fractionStops, unint32_t fractionStopsCount,
        int direction, float geoWidth, float geoHeight,  std::array<float, 9>& mat) : SkHpsArg(srcRect, dstRect)
    {
        this->blurRadius = sgm;
        this->fractionStops = fractionStops;
        this->fractionStopsCount = fractionStopsCount;
        this->direction = direction;
        this->geoWidth = geoWidth;
        this->geoHeight = geoHeight;
        this->mat = mat;
    }
    SkHpsEffect GetEffectType()
    {
        return SkHpsEffect::LINEAR_GRADIENT_BLUR;
    }
};

#endif
