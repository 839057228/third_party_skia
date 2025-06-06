/*
 * Copyright 2020 Google LLC
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "gpu/d3d/GrD3DUtil.h"

#include "gpu/GrDataUtils.h"
#include "gpu/GrDirectContextPriv.h"
#include "gpu/d3d/GrD3DGpu.h"
#include "sksl/SkSLCompiler.h"

bool GrDxgiFormatIsCompressed(DXGI_FORMAT format) {
    switch (format) {
        case DXGI_FORMAT_BC1_UNORM:
            return true;
        default:
            return false;
    }
    SkUNREACHABLE;
}
