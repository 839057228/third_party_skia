/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "src/core/SkSDFFilter.h"
#include "hitrace_meter.h"

#ifdef SK_ENABLE_SDF_BLUR_SWITCH
#include <parameters.h>
#endif

namespace SDFBlur {

static bool GetSDFBlurEnabled()
{
#ifdef SK_ENABLE_SDF_BLUR_SWITCH
    constexpr int enableFlag = 1;
    static bool enabled = std::atoi(
        (OHOS::system::GetParameter("persist.sys.graphic.SDFBlurEnabled", "1")).c_str()) == enableFlag;
    return enabled;
#else
    return false;
#endif
}

static bool GetSDFBlurRectEnabled()
{
#ifdef SK_ENABLE_SDF_BLUR_SWITCH
    constexpr int enableFlag = 1;
    static bool enabled = std::atoi(
        (OHOS::system::GetParameter("persist.sys.graphic.SDFBlurRectEnabled", "1")).c_str()) == enableFlag;
    return enabled;
#else
    return false;
#endif
}

// Only the equal Radii RRect or Rect use SDFblur.
bool isSDFBlur(const GrStyledShape& shape)
{
    SkRRect srcRRect;
    bool inverted;
    if (!shape.asRRect(&srcRRect, nullptr, nullptr, &inverted) || inverted ||
        !(srcRRect.getType() == SkRRect::kSimple_Type) ||
        (!(srcRRect.getType() == SkRRect::kRect_Type) && !GetSDFBlurRectEnabled()) ||
        !GetSDFBlurEnabled()) {
        return false;
    }
    return true;
}

static bool clip_bounds_quick_reject(const SkIRect& clipBounds, const SkIRect& rect)
{
    return clipBounds.isEmpty() || rect.isEmpty() || !SkIRect::Intersects(clipBounds, rect);
}

static sk_sp<SkData> create_data(const SkIRect& drawRect, const SkIRect& origDevBounds)
{
    DrawRectData drawRectData { {drawRect.fLeft - origDevBounds.fLeft,
                                 drawRect.fTop - origDevBounds.fTop},
                                drawRect.size() };

    return SkData::MakeWithCopy(&drawRectData, sizeof(drawRectData));
}

static SkIRect extract_draw_rect_from_data(SkData* data, const SkIRect& origDevBounds)
{
    auto drawRectData = static_cast<const DrawRectData*>(data->data());

    return SkIRect::MakeXYWH(origDevBounds.fLeft + drawRectData->fOffset.fX,
        origDevBounds.fTop + drawRectData->fOffset.fY, drawRectData->fSize.fWidth, drawRectData->fSize.fHeight);
}

static bool get_unclipped_shape_dev_bounds(const GrStyledShape& shape, const SkMatrix& matrix, SkIRect* devBounds)
{
    SkRect shapeBounds = shape.styledBounds();
    if (shapeBounds.isEmpty()) {
        return false;
    }
    SkRect shapeDevBounds;
    matrix.mapRect(&shapeDevBounds, shapeBounds);
    static constexpr int32_t kMaxInt = 2147483520;
    if (!shapeDevBounds.intersect(SkRect::MakeLTRB(INT32_MIN, INT32_MIN, kMaxInt, kMaxInt))) {
        return false;
    }
    // Make sure that the resulting SkIRect can have representable width and height
    if (SkScalarRoundToInt(shapeDevBounds.width()) > kMaxInt ||
        SkScalarRoundToInt(shapeDevBounds.height()) > kMaxInt) {
        return false;
    }
    shapeDevBounds.roundOut(devBounds);
    return true;
}

static bool get_shape_and_clip_bounds(skgpu::v1::SurfaceDrawContext* sdc, const GrClip* clip,
    const GrStyledShape& shape, const SkMatrix& matrix, SkIRect* unclippedDevShapeBounds, SkIRect* devClipBounds)
{
    // compute bounds as intersection of rt size, clip, and path
    *devClipBounds = clip ? clip->getConservativeBounds()
                          : SkIRect::MakeWH(sdc->width(), sdc->height());

    if (!get_unclipped_shape_dev_bounds(shape, matrix, unclippedDevShapeBounds)) {
        *unclippedDevShapeBounds = SkIRect::MakeEmpty();
        return false;
    }

    return true;
}

static bool draw_mask_no_xFormed(skgpu::v1::SurfaceDrawContext* sdc, const GrClip* clip, const SkMatrix& viewMatrix,
    const SkIRect& maskBounds, GrPaint&& paint, GrSurfaceProxyView mask, const SkMaskFilterBase* maskFilter)
{
    // get blur radius
    float noxFormedSigma3 = 0.f;
    if (!maskFilter->getNoxFormedSigma3(noxFormedSigma3)) {
        return false;
    }

    SkMatrix matrix2 =
            SkMatrix::Translate(-SkIntToScalar(noxFormedSigma3), -SkIntToScalar(noxFormedSigma3));
    SkMatrix matrix;
    matrix.preConcat(viewMatrix);
    matrix.preConcat(matrix2);
    paint.setCoverageFragmentProcessor(GrTextureEffect::Make(std::move(mask), kUnknown_SkAlphaType));
    sdc->drawRect(clip, std::move(paint), GrAA::kYes, matrix,
                  SkRect::MakeXYWH(0, 0, maskBounds.width(), maskBounds.height()));
    return true;
}

// Create a mask of 'shape' and return the resulting surfaceDrawContext
static std::unique_ptr<skgpu::v1::SurfaceDrawContext> create_mask_GPU_no_xFormed(GrRecordingContext* rContext,
    const SkIRect& maskRect, const SkMatrix& origViewMatrix, const GrStyledShape& shape,
    int sampleCnt, const SkMaskFilterBase* filter)
{
    SkSurfaceProps defaultSurfaceProps;

    auto approxSize = GrResourceProvider::MakeApprox(maskRect.size());
    auto sdc = skgpu::v1::SurfaceDrawContext::MakeWithFallback(rContext, GrColorType::kAlpha_8,
        nullptr, SkBackingFit::kExact, approxSize, defaultSurfaceProps, sampleCnt,
        GrMipmapped::kNo, GrProtected::kNo, kMaskOrigin);
    if (!sdc) {
        return nullptr;
    }

    sdc->clear(SK_PMColor4fTRANSPARENT);

    // setup new clip
    GrFixedClip clip(sdc->dimensions(), SkIRect::MakeWH(maskRect.width(), maskRect.height()));

    SkRRect srcRRect;
    bool inverted;
    if (!shape.asRRect(&srcRRect, nullptr, nullptr, &inverted) || inverted) {
        return {};
    }
    return sdc;
}

static bool compute_key_and_clip_bounds_no_xFormed(GrUniqueKey* maskKey, SkIRect* boundsForClip,
    const GrCaps* caps, const SkMatrix& viewMatrix, bool inverseFilled, const SkMaskFilterBase* maskFilter,
    const GrStyledShape& shape, const SkIRect& unclippedDevShapeBounds, const SkIRect& devClipBounds)
{
    *boundsForClip = devClipBounds;

#ifndef SK_DISABLE_MASKFILTERED_MASK_CACHING
    bool useCache = !inverseFilled && viewMatrix.preservesAxisAlignment() &&
                    shape.hasUnstyledKey() && as_MFB(maskFilter)->asABlur(nullptr);
    if (useCache) {
        SkIRect clippedMaskRect;
        SkIRect unClippedMaskRect;
        maskFilter->canFilterMaskGPU(shape, unclippedDevShapeBounds, devClipBounds,
                                     viewMatrix, &clippedMaskRect);
        maskFilter->canFilterMaskGPU(shape, unclippedDevShapeBounds, unclippedDevShapeBounds,
                                     viewMatrix, &unClippedMaskRect);
        if (clippedMaskRect.isEmpty()) {
            return false;
        }

        int unclippedWidth = unClippedMaskRect.width();
        int unclippedHeight = unClippedMaskRect.height();
        int64_t unclippedArea = sk_64_mul(unclippedWidth, unclippedHeight);
        int64_t clippedArea = sk_64_mul(clippedMaskRect.width(), clippedMaskRect.height());
        int maxTextureSize = caps->maxTextureSize();
        // Use the cache only if >50% of the filtered mask is visible.
        constexpr int factor = 2;
        if (unclippedArea > factor * clippedArea || unclippedWidth > maxTextureSize ||
            unclippedHeight > maxTextureSize) {
            useCache = false;
        } else {
            // Make the clip not affect the mask
            *boundsForClip = unclippedDevShapeBounds;
        }
    }

    if (useCache) {
        static const GrUniqueKey::Domain kDomain = GrUniqueKey::GenerateDomain();
        constexpr int keyNum = 3;
        GrUniqueKey::Builder builder(maskKey, kDomain, keyNum + shape.unstyledKeySize(),
                                     "Mask Filtered Masks");

        SkScalar tx = viewMatrix.get(SkMatrix::kMTransX);
        SkScalar ty = viewMatrix.get(SkMatrix::kMTransY);
        // Allow 8 bits each in x and y of subpixel positioning. But, note that we're allowing
        // reuse for integer translations.
        SkFixed fracX = SkScalarToFixed(SkScalarFraction(tx)) & 0x0000FF00;
        SkFixed fracY = SkScalarToFixed(SkScalarFraction(ty)) & 0x0000FF00;

        uint32_t styleBits = shape.style().isSimpleHairline()
                                    ? ((shape.style().strokeRec().getCap() << 1) | 1)
                                    : 0;
        constexpr int optFactorR = 8;
        constexpr int optFactorL = 16;
        constexpr int keyIndexS = 2;
        constexpr int keyIndexT = 3;
        builder[0] = fracX | (fracY >> optFactorR) | (styleBits << optFactorL);

        SkMaskFilterBase::BlurRec rec;
        SkAssertResult(as_MFB(maskFilter)->asABlur(&rec));
        builder[1] = rec.fStyle;
        builder[keyIndexS] = SkFloat2Bits(rec.fSigma);
        shape.writeUnstyledKey(&builder[keyIndexT]);
    }
#endif
    return true;
}

static GrSurfaceProxyView hw_create_filtered_mask_no_xFormed(GrDirectContext* dContext,
    skgpu::v1::SurfaceDrawContext* sdc, const SkMatrix& viewMatrix, const GrStyledShape& shape,
    const SkMaskFilterBase* filter, const SkIRect& unclippedDevShapeBounds, const SkIRect& clipBounds,
    SkIRect* maskRect, GrUniqueKey* key)
{
    if (!filter->canFilterMaskGPUNoxFormed(shape, unclippedDevShapeBounds,
                                           clipBounds, viewMatrix, maskRect)) {
        return {};
    }

    if (clip_bounds_quick_reject(clipBounds, *maskRect)) {
        // clipped out
        return {};
    }

    auto threadSafeCache = dContext->priv().threadSafeCache();

    GrSurfaceProxyView lazyView;
    sk_sp<GrThreadSafeCache::Trampoline> trampoline;

    if (key->isValid()) {
        // In this case, we want GPU-filtered masks to have priority over SW-generated ones so
        // we pre-emptively add a lazy-view to the cache and fill it in later.
        std::tie(lazyView, trampoline) = GrThreadSafeCache::CreateLazyView(
            dContext, GrColorType::kAlpha_8, maskRect->size(),
            kMaskOrigin, SkBackingFit::kApprox);
        if (!lazyView) {
            return {}; // fall back to a SW-created mask - 'create_mask_GPU' probably won't succeed
        }

        key->setCustomData(create_data(*maskRect, unclippedDevShapeBounds));
        auto [cachedView, data] = threadSafeCache->findOrAddWithData(*key, lazyView);
        if (cachedView != lazyView) {
            // In this case, the gpu-thread lost out to a recording thread - use its result.
            SkASSERT(data);
            SkASSERT(cachedView.asTextureProxy());
            SkASSERT(cachedView.origin() == kMaskOrigin);

            *maskRect = extract_draw_rect_from_data(data.get(), unclippedDevShapeBounds);
            return cachedView;
        }
    }

    SkRRect srcRRect;
    bool inverted;
    GrSurfaceProxyView filteredMaskView;
    std::unique_ptr<skgpu::v1::SurfaceDrawContext> maskSDC;
    if (!shape.asRRect(&srcRRect, nullptr, nullptr, &inverted) || inverted) {
        return {};
    } else {
        HITRACE_METER_NAME(HITRACE_TAG_GRAPHIC_AGP, "hw_create_filtered_mask_no_xFormed:: Cache Invalid");
        maskSDC = create_mask_GPU_no_xFormed(dContext, *maskRect, viewMatrix,
                                             shape, sdc->numSamples(), filter);
        if (!maskSDC) {
            if (key->isValid()) {
                // It is very unlikely that 'create_mask_GPU' will fail after 'CreateLazyView'
                // succeeded but, if it does, remove the lazy-view from the cache and fallback to
                // a SW-created mask. Note that any recording threads that glommed onto the
                // lazy-view will have to, later, drop those draws.
                threadSafeCache->remove(*key);
            }
            return {};
        }
        filteredMaskView = filter->filterMaskGPUNoxFormed(dContext,
            maskSDC->readSurfaceView(), maskSDC->colorInfo().colorType(),
            maskSDC->colorInfo().alphaType(), viewMatrix, *maskRect, srcRRect);
    }
    if (!filteredMaskView) {
        if (key->isValid()) {
            // Remove the lazy-view from the cache and fallback to a SW-created mask. Note that
            // any recording threads that glommed onto the lazy-view will have to, later, drop
            // those draws.
            threadSafeCache->remove(*key);
        }
        return {};
    }

    if (key->isValid()) {
        SkASSERT(filteredMaskView.dimensions() == lazyView.dimensions());
        SkASSERT(filteredMaskView.swizzle() == lazyView.swizzle());
        SkASSERT(filteredMaskView.origin() == lazyView.origin());

        trampoline->fProxy = filteredMaskView.asTextureProxyRef();
        return lazyView;
    }

    return filteredMaskView;
}

static bool drawSDFRRectBlurNoxFormed(GrDirectContext* dContext,
    skgpu::v1::SurfaceDrawContext* sdc, const GrClip* clip, SkIRect& maskRect,
    GrUniqueKey& maskKey, SkIRect& boundsForClip, const SkMatrix& viewMatrix, const bool& inverseFilled,
    const SkMaskFilterBase* maskFilter, const GrStyledShape* shape, SkIRect& unclippedDevShapeBounds,
    SkIRect& devClipBounds, GrPaint& paint, GrSurfaceProxyView& filteredMaskView)
{
    if (!compute_key_and_clip_bounds_no_xFormed(&maskKey, &boundsForClip, sdc->caps(),
        viewMatrix, inverseFilled, maskFilter, *shape, unclippedDevShapeBounds, devClipBounds)) {
        return true; // 'shape' was entirely clipped out
    }
    filteredMaskView = hw_create_filtered_mask_no_xFormed(dContext, sdc,
        viewMatrix, *shape, maskFilter, unclippedDevShapeBounds, boundsForClip, &maskRect, &maskKey);
    if (filteredMaskView) {
        if (draw_mask_no_xFormed(sdc, clip, viewMatrix, maskRect, std::move(paint),
                                 std::move(filteredMaskView), maskFilter)) {
            return true;
        }
        assert_alive(paint);
    }

    return false;
}

bool draw_shape_with_mask_filter_no_xFormed(GrRecordingContext* rContext,  skgpu::v1::SurfaceDrawContext* sdc,
    const GrClip* clip, GrPaint&& paint, const SkMatrix& viewMatrix, const SkMaskFilterBase* maskFilter,
    const GrStyledShape& origShape)
{
    SkASSERT(maskFilter);

    const GrStyledShape* shape = &origShape;
    SkTLazy<GrStyledShape> tmpShape;

    if (origShape.style().applies()) {
        SkScalar styleScale =  GrStyle::MatrixToScaleFactor(viewMatrix);
        if (styleScale == 0) {
            return false;
        }

        tmpShape.init(origShape.applyStyle(GrStyle::Apply::kPathEffectAndStrokeRec, styleScale));
        if (tmpShape->isEmpty()) {
            return false;
        }

        shape = tmpShape.get();
    }

    assert_alive(paint);

    // If the path is hairline, ignore inverse fill.
    bool inverseFilled = shape->inverseFilled() &&
                         !GrIsStrokeHairlineOrEquivalent(shape->style(), viewMatrix, nullptr);

    SkIRect unclippedDevShapeBounds;
    SkIRect devClipBounds;
    if (!get_shape_and_clip_bounds(sdc, clip, *shape, viewMatrix,
                                   &unclippedDevShapeBounds, &devClipBounds)) {
        if (!inverseFilled) {
            return false;
        }
    }

    GrUniqueKey maskKey;
    SkIRect boundsForClip;
    GrSurfaceProxyView filteredMaskView;
    SkIRect maskRect;

    if (!maskFilter->canFilterMaskGPUNoxFormed(*shape, unclippedDevShapeBounds,
        devClipBounds, viewMatrix, &maskRect)) {
        // Sigma too small will go to sw_filter, do not use Key without scale and draw_mask_no_matrix.
        // Cache texture and draw method would be mismatch, use GaussianBlur.
        return false;
    }

    if (auto dContext = rContext->asDirectContext()) {
        if (drawSDFRRectBlurNoxFormed(dContext, sdc, clip, maskRect, maskKey, boundsForClip,
            viewMatrix, inverseFilled, maskFilter, shape, unclippedDevShapeBounds, devClipBounds,
            paint, filteredMaskView)) {
            return true;
        }
    }
    // SDFRRectBlur failed, use GaussianBlur.
    return false;
}

static std::unique_ptr<skgpu::v1::SurfaceDrawContext> sdf_2d(GrRecordingContext* rContext,
    GrSurfaceProxyView srcView, GrColorType srcColorType, const SkIRect& srcBounds,
    const SkIRect& dstBounds, int radiusX, int radiusY, SkScalar sigmaX, SkScalar sigmaY,
    float noxFormedSigma, SkTileMode mode, sk_sp<SkColorSpace> finalCS, SkBackingFit dstFit,
    const SkRRect& srcRRect)
{
    SkASSERT(radiusX && radiusY);
    SkASSERT(!SkGpuBlurUtils::IsEffectivelyZeroSigma(sigmaX) &&
             !SkGpuBlurUtils::IsEffectivelyZeroSigma(sigmaY));
    // Create the sdc with default SkSurfaceProps. Gaussian blurs will soon use a
    // SurfaceFillContext, at which point the SkSurfaceProps won't exist anymore.
    auto sdc = skgpu::v1::SurfaceDrawContext::Make(
        rContext, srcColorType, std::move(finalCS), dstFit, dstBounds.size(), SkSurfaceProps(),
        1, GrMipmapped::kNo, srcView.proxy()->isProtected(), srcView.origin());
    if (!sdc) {
        return nullptr;
    }

    GrPaint paint;
    auto sdfFp = GrSDFBlurEffect::Make(rContext, noxFormedSigma, srcRRect);

    paint.setColorFragmentProcessor(std::move(sdfFp));
    paint.setPorterDuffXPFactory(SkBlendMode::kSrc);

    sdc->drawPaint(nullptr, std::move(paint), SkMatrix::I());

    return sdc;
}

std::unique_ptr<skgpu::v1::SurfaceDrawContext> SDFBlur(GrRecordingContext* rContext,
    GrSurfaceProxyView srcView, GrColorType srcColorType, SkAlphaType srcAlphaType,
    sk_sp<SkColorSpace> colorSpace, SkIRect dstBounds, SkIRect srcBounds,
    float sigmaX, float sigmaY, float noxFormedSigma, SkTileMode mode,
    const SkRRect& srcRRect, SkBackingFit fit)
{
    SkASSERT(rContext);
    TRACE_EVENT2("skia.gpu", "SDFBlur", "sigmaX", sigmaX, "sigmaY", sigmaY);

    if (!srcView.asTextureProxy()) {
        return nullptr;
    }

    int maxRenderTargetSize = rContext->priv().caps()->maxRenderTargetSize();
    if (dstBounds.width() > maxRenderTargetSize || dstBounds.height() > maxRenderTargetSize) {
        return nullptr;
    }

    int radiusX = SkGpuBlurUtils::SigmaRadius(sigmaX);
    int radiusY = SkGpuBlurUtils::SigmaRadius(sigmaY);

    return sdf_2d(rContext, std::move(srcView), srcColorType, srcBounds,
        dstBounds, radiusX, radiusY, sigmaX, sigmaY, noxFormedSigma, mode,
        std::move(colorSpace), fit, srcRRect);
}

} // SDFBlur
