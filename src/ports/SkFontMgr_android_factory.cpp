/*
 * Copyright 2015 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */
#include "core/SkTypes.h"
#if defined(SK_BUILD_FOR_ANDROID)

#include "core/SkFontMgr.h"
#include "ports/SkFontMgr_android.h"

sk_sp<SkFontMgr> SkFontMgr::Factory() {
    return SkFontMgr_New_Android(nullptr);
}

#endif//defined(SK_BUILD_FOR_ANDROID)
