/*
 * Copyright 2022 Google LLC
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "effects/colorfilters/SkGaussianColorFilter.h"

#include "core/SkColorFilter.h"
#include "core/SkFlattenable.h"
#include "core/SkRefCnt.h"
#include "core/SkTypes.h"
#include "core/SkColorFilterPriv.h"
#include "core/SkEffectPriv.h"
#include "core/SkRasterPipeline.h"
#include "core/SkRasterPipelineOpList.h"
#include "effects/colorfilters/SkColorFilterBase.h"

SkGaussianColorFilter::SkGaussianColorFilter() : SkColorFilterBase() {}

bool SkGaussianColorFilter::appendStages(const SkStageRec& rec, bool shaderIsOpaque) const {
    rec.fPipeline->append(SkRasterPipelineOp::gauss_a_to_rgba);
    return true;
}

sk_sp<SkFlattenable> SkGaussianColorFilter::CreateProc(SkReadBuffer&) {
    return SkColorFilterPriv::MakeGaussian();
}

sk_sp<SkColorFilter> SkColorFilterPriv::MakeGaussian() {
    return sk_sp<SkColorFilter>(new SkGaussianColorFilter);
}
