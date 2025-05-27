/*
 * Copyright 2017 Google Inc.
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "gpu/GrOnFlushResourceProvider.h"

#include "gpu/GrDirectContext.h"
#include "gpu/GrRecordingContext.h"
#include "gpu/GrDirectContextPriv.h"
#include "gpu/GrDrawingManager.h"
#include "gpu/GrProxyProvider.h"
#include "gpu/GrRecordingContextPriv.h"
#include "gpu/GrResourceProvider.h"
#include "gpu/GrSurfaceProxy.h"
#include "gpu/GrSurfaceProxyPriv.h"
#include "gpu/GrTextureResolveRenderTask.h"

bool GrOnFlushResourceProvider::instatiateProxy(GrSurfaceProxy* proxy) {
    SkASSERT(proxy->canSkipResourceAllocator());

    // TODO: this class should probably just get a GrDirectContext
    auto direct = fDrawingMgr->getContext()->asDirectContext();
    if (!direct) {
        return false;
    }

    auto resourceProvider = direct->priv().resourceProvider();

    if (proxy->isLazy()) {
        return proxy->priv().doLazyInstantiation(resourceProvider);
    }

    return proxy->instantiate(resourceProvider);
}

const GrCaps* GrOnFlushResourceProvider::caps() const {
    return fDrawingMgr->getContext()->priv().caps();
}
