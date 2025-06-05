/*
 * Copyright 2018 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "gm.h"
#include "core/SkCanvas.h"
#include "core/SkImage.h"
#include "core/SkRefCnt.h"
#include "tools/DecodeUtils.h"
#include "tools/Resources.h"

DEF_SIMPLE_GM(makeRasterImage, canvas, 128,128) {
    if (auto img = ToolUtils::GetResourceAsImage("images/color_wheel.png")) {
        canvas->drawImage(img->makeRasterImage(), 0,0);
    }
}
