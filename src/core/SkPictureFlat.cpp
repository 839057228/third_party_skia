/*
 * Copyright 2011 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "core/SkColorFilter.h"
#include "core/SkMaskFilter.h"
#include "core/SkShader.h"
#include "core/SkTypeface.h"
#include "private/SkChecksum.h"
#include "core/SkPictureFlat.h"

#include <memory>

///////////////////////////////////////////////////////////////////////////////

void SkTypefacePlayback::setCount(size_t count) {
    fCount = count;
    fArray = std::make_unique<sk_sp<SkTypeface>[]>(count);
}
