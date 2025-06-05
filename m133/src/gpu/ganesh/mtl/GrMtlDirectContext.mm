/*
 * Copyright 2024 Google LLC
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */
#include "gpu/ganesh/mtl/GrMtlDirectContext.h"

#include "gpu/ganesh/GrDirectContext.h"
#include "gpu/ganesh/mtl/GrMtlBackendContext.h"
#include "gpu/ganesh/GrContextThreadSafeProxyPriv.h"
#include "gpu/ganesh/GrDirectContextPriv.h"
#include "gpu/ganesh/mtl/GrMtlTrampoline.h"

namespace GrDirectContexts {
sk_sp<GrDirectContext> MakeMetal(const GrMtlBackendContext& backendContext) {
    GrContextOptions defaultOptions;
    return MakeMetal(backendContext, defaultOptions);
}

sk_sp<GrDirectContext> MakeMetal(const GrMtlBackendContext& backendContext,
                                 const GrContextOptions& options) {
    sk_sp<GrDirectContext> direct = GrDirectContextPriv::Make(
            GrBackendApi::kMetal,
            options,
            GrContextThreadSafeProxyPriv::Make(GrBackendApi::kMetal, options));

    GrDirectContextPriv::SetGpu(direct,
                                GrMtlTrampoline::MakeGpu(backendContext, options, direct.get()));
    if (!GrDirectContextPriv::Init(direct)) {
        return nullptr;
    }

    return direct;
}
}  // namespace GrDirectContexts
