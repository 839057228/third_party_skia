/*
 * Copyright 2015 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#ifndef BlurOp_DEFINED
#define BlurOp_DEFINED

#include "include/gpu/GrBackendSurface.h"
#include "include/gpu/GrTypes.h"
#include "src/gpu/ops/GrOp.h"
#include "include/core/SkBlurTypes.h"

class GrOpFlushState;
class GrRecordingContext;

namespace skgpu::v1 {

class BlurOp final : public GrOp {
public:
    DEFINE_OP_CLASS_ID

    const char* name() const override { return "Blur"; }

private:
    friend class GrOp; // for ctors

    BlurOp(GrSurfaceProxyView proxyView, const SkBlurArg& blurArg);

    CombineResult onCombineIfPossible(GrOp* t, SkArenaAlloc*, const GrCaps& caps) override;

    void onPrePrepare(GrRecordingContext*, const GrSurfaceProxyView& writeView, GrAppliedClip*,
                      const GrDstProxyView&, GrXferBarrierFlags renderPassXferBarriers,
                      GrLoadOp colorLoadOp) override {}

    void onPrepare(GrOpFlushState*) override {}

    void onExecute(GrOpFlushState* state, const SkRect& chainBounds) override;

    GrSurfaceProxyView    fProxyView;
    SkBlurArg             skBlurArg;
};

} // namespace skgpu::v1

#endif // BlurOp_DEFINED