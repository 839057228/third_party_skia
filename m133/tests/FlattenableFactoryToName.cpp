/*
 * Copyright 2015 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "core/SkBitmap.h"
#include "core/SkColor.h"
#include "core/SkFlattenable.h"
#include "core/SkImage.h"
#include "core/SkImageFilter.h"
#include "core/SkRefCnt.h"
#include "core/SkSamplingOptions.h"
#include "core/SkShader.h"
#include "include/effects/SkImageFilters.h"
#include "Test.h"

static void test_flattenable(skiatest::Reporter* r,
                             const SkFlattenable* f,
                             const char* desc) {
    if (f) {
        SkFlattenable::Factory factory = f->getFactory();
        REPORTER_ASSERT(r, factory);
        if (factory) {
            if (!SkFlattenable::FactoryToName(factory)) {
                ERRORF(r, "SkFlattenable::FactoryToName() fails with %s.", desc);
            }
        }
    }
}

DEF_TEST(FlattenableFactoryToName, r) {
    sk_sp<SkImageFilter> filter(SkImageFilters::Blur(0.2f, 0.7f, nullptr));
    test_flattenable(r, filter.get(), "SkImageFilters::Blur()");

    SkBitmap bm;
    bm.allocN32Pixels(8, 8);
    bm.eraseColor(SK_ColorCYAN);
    sk_sp<SkImage> image(bm.asImage());
    test_flattenable(r, image->makeShader(SkSamplingOptions()).get(), "SkImage::newShader()");
}
