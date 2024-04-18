/*
 * Copyright 2017 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "src/gpu/ops/BlurOp.h"

#include "src/gpu/GrOpFlushState.h"
#include "src/gpu/GrOpsRenderPass.h"

namespace skgpu::v1 {

BlurOp::BlurOp(GrSurfaceProxyView proxyView, const SkBlurArg& blurArg)
    : GrOp(ClassID())
    , fProxyView(proxyView)
    , skBlurArg(blurArg){
    this->setBounds(skBlurArg.srcRect, HasAABloat::kNo, IsHairline::kNo);
}

GrOp::CombineResult BlurOp::onCombineIfPossible(GrOp* t, SkArenaAlloc*, const GrCaps& caps) {
    return CombineResult::kCannotCombine;
}

void BlurOp::onExecute(GrOpFlushState* state, const SkRect& chainBounds) {
    SkASSERT(state->opsRenderPass());
    state->opsRenderPass()->drawBlurImage(fProxyView.proxy(), skBlurArg);
}

} // namespace skgpu::v1
