/*
 * Copyright 2018 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "gm.h"
#include "core/SkBlendMode.h"
#include "core/SkBlurTypes.h"
#include "core/SkCanvas.h"
#include "core/SkColor.h"
#include "core/SkCoverageMode.h"
#include "core/SkFont.h"
#include "core/SkImage.h"
#include "core/SkImageFilter.h"
#include "core/SkImageInfo.h"
#include "core/SkMaskFilter.h"
#include "core/SkMatrix.h"
#include "core/SkPaint.h"
#include "core/SkPath.h"
#include "core/SkPicture.h"
#include "core/SkPictureRecorder.h"
#include "core/SkPoint.h"
#include "core/SkRect.h"
#include "core/SkRefCnt.h"
#include "core/SkScalar.h"
#include "core/SkShader.h"
#include "core/SkString.h"
#include "core/SkSurface.h"
#include "core/SkTileMode.h"
#include "core/SkTypes.h"
#include "effects/SkGradientShader.h"
#include "effects/SkImageFilters.h"
#include "effects/SkShaderMaskFilter.h"
#include "utils/SkTextUtils.h"
#include "core/SkBlendModePriv.h"
#include "tools/Resources.h"
#include "tools/ToolUtils.h"

#include <initializer_list>

static sk_sp<SkShader> make_shader(const SkRect& r) {
    const SkPoint pts[] = {
        { r.fLeft, r.fTop }, { r.fRight, r.fBottom },
    };
    const SkColor colors[] = { 0, SK_ColorWHITE };
    return SkGradientShader::MakeLinear(pts, colors, nullptr, 2, SkTileMode::kRepeat);
}

DEF_SIMPLE_GM(shadermaskfilter_gradient, canvas, 512, 512) {
    SkRect r = { 0, 0, 100, 150 };
    auto shader = make_shader(r);
    auto mf = SkShaderMaskFilter::Make(shader);

    canvas->translate(20, 20);
    canvas->scale(2, 2);

    SkPaint paint;
    paint.setMaskFilter(mf);
    paint.setColor(SK_ColorRED);
    paint.setAntiAlias(true);
    canvas->drawOval(r, paint);
}
