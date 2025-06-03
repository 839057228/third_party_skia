/*
 * Copyright 2015 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "core/SkAlphaType.h"
#include "core/SkBitmap.h"
#include "core/SkColor.h"
#include "core/SkColorType.h"
#include "core/SkImage.h" // IWYU pragma: keep
#include "core/SkImageInfo.h"
#include "core/SkRefCnt.h"
#include "Test.h"

DEF_TEST(ImageFrom565Bitmap, r) {
    SkBitmap bm;
    bm.allocPixels(SkImageInfo::Make(
        5, 7, kRGB_565_SkColorType, kOpaque_SkAlphaType));
    bm.eraseColor(SK_ColorBLACK);
    REPORTER_ASSERT(r, bm.asImage() != nullptr);
}
