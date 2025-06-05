/*
 * Copyright 2017 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "core/SkBlurTypes.h"
#include "core/SkCanvas.h"
#include "core/SkImageInfo.h"
#include "core/SkMaskFilter.h"
#include "core/SkPaint.h"
#include "core/SkRefCnt.h"
#include "core/SkSamplingOptions.h"
#include "core/SkSurface.h"
#include "include/effects/SkImageFilters.h"
#include "Test.h"
#include "tools/DecodeUtils.h"

DEF_TEST(skbug_6389, r) {
    auto s = SkSurfaces::Raster(SkImageInfo::MakeN32Premul(100, 100));
    SkPaint p;
    p.setMaskFilter(SkMaskFilter::MakeBlur(SkBlurStyle::kNormal_SkBlurStyle, 5));
    p.setImageFilter(SkImageFilters::Image(ToolUtils::GetResourceAsImage("images/mandrill_512.png"),
                                           {0, 0, 0, 0},
                                           {0, 0, 0, 0},
                                           SkSamplingOptions()));
    s->getCanvas()->drawPaint(p);
}
