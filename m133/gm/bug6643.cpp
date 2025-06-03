/*
 * Copyright 2017 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "gm.h"
#include "core/SkCanvas.h"
#include "core/SkColor.h"
#include "core/SkPaint.h"
#include "core/SkPicture.h"
#include "core/SkPictureRecorder.h"
#include "core/SkRefCnt.h"
#include "core/SkShader.h"
#include "core/SkTileMode.h"
#include "core/SkTypes.h"
#include "effects/SkGradientShader.h"

DEF_SIMPLE_GM(bug6643, canvas, 200, 200) {
    SkColor colors[] = { SK_ColorTRANSPARENT, SK_ColorGREEN, SK_ColorTRANSPARENT };

    SkPaint p;
    p.setAntiAlias(true);
    p.setShader(SkGradientShader::MakeSweep(100, 100, colors, nullptr, std::size(colors),
                                            SkGradientShader::kInterpolateColorsInPremul_Flag,
                                            nullptr));

    SkPictureRecorder recorder;
    recorder.beginRecording(200, 200)->drawPaint(p);

    p.setShader(recorder.finishRecordingAsPicture()->makeShader(
                                            SkTileMode::kRepeat, SkTileMode::kRepeat,
                                            SkFilterMode::kNearest, nullptr, nullptr));
    canvas->drawColor(SK_ColorWHITE);
    canvas->drawPaint(p);
}
