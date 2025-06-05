/*
 * Copyright 2023 Google LLC
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include "core/SkTypes.h"

#if defined(SK_BUILD_FOR_ANDROID) && __ANDROID_API__ >= 26

#include "include/android/AHardwareBufferUtils.h"
#include "include/android/GrAHardwareBufferUtils.h"
#include "include/android/SkSurfaceAndroid.h"
#include "core/SkCanvas.h"
#include "core/SkColorSpace.h"
#include "core/SkColorType.h"
#include "core/SkImage.h"
#include "core/SkPoint.h"
#include "core/SkRect.h"
#include "core/SkSize.h"
#include "core/SkSurface.h"
#include "core/SkSurfaceProps.h"
#include "gpu/GpuTypes.h"
#include "gpu/ganesh/GrBackendSurface.h"
#include "gpu/ganesh/GrContextThreadSafeProxy.h"
#include "gpu/ganesh/GrDirectContext.h"
#include "gpu/ganesh/GrRecordingContext.h"
#include "gpu/ganesh/GrTypes.h"
#include "gpu/ganesh/SkSurfaceGanesh.h"
#include "private/base/SkTo.h"
#include "include/private/chromium/GrSurfaceCharacterization.h"
#include "private/gpu/ganesh/GrTypesPriv.h"
#include "src/core/SkDevice.h"
#include "src/core/SkSurfacePriv.h"
#include "gpu/RefCntedCallback.h"
#include "gpu/SkBackingFit.h"
#include "gpu/SkRenderEngineAbortf.h"
#include "gpu/ganesh/Device.h"
#include "gpu/ganesh/GrCaps.h"
#include "gpu/ganesh/GrContextThreadSafeProxyPriv.h"
#include "gpu/ganesh/GrDirectContextPriv.h"
#include "gpu/ganesh/GrGpuResourcePriv.h"
#include "gpu/ganesh/GrProxyProvider.h"
#include "gpu/ganesh/GrRecordingContextPriv.h"
#include "gpu/ganesh/GrRenderTarget.h"
#include "gpu/ganesh/GrRenderTargetProxy.h"
#include "gpu/ganesh/GrSurfaceProxy.h"
#include "gpu/ganesh/GrSurfaceProxyPriv.h"
#include "gpu/ganesh/GrSurfaceProxyView.h"
#include "gpu/ganesh/GrTexture.h"
#include "gpu/ganesh/GrTextureProxy.h"
#include "gpu/ganesh/image/SkImage_Ganesh.h"
#include "gpu/ganesh/surface/SkSurface_Ganesh.h"
#include "src/image/SkImage_Base.h"

#include <algorithm>
#include <cstddef>
#include <utility>

#include <android/hardware_buffer.h>

namespace SkSurfaces {

sk_sp<SkSurface> WrapAndroidHardwareBuffer(GrDirectContext* dContext,
                                           AHardwareBuffer* hardwareBuffer,
                                           GrSurfaceOrigin origin,
                                           sk_sp<SkColorSpace> colorSpace,
                                           const SkSurfaceProps* surfaceProps,
                                           bool fromWindow) {
    AHardwareBuffer_Desc bufferDesc;
    AHardwareBuffer_describe(hardwareBuffer, &bufferDesc);

    if (!SkToBool(bufferDesc.usage & AHARDWAREBUFFER_USAGE_GPU_COLOR_OUTPUT)) {
        return nullptr;
    }

    bool isTextureable = SkToBool(bufferDesc.usage & AHARDWAREBUFFER_USAGE_GPU_SAMPLED_IMAGE);
    if (!isTextureable) {
        return nullptr;
    }

    GrBackendFormat backendFormat = GrAHardwareBufferUtils::GetBackendFormat(
            dContext, hardwareBuffer, bufferDesc.format, true);
    if (!backendFormat.isValid()) {
        return nullptr;
    }

    GrAHardwareBufferUtils::DeleteImageProc deleteImageProc = nullptr;
    GrAHardwareBufferUtils::UpdateImageProc updateImageProc = nullptr;
    GrAHardwareBufferUtils::TexImageCtx deleteImageCtx = nullptr;

    bool isProtectedContent =
            SkToBool(bufferDesc.usage & AHARDWAREBUFFER_USAGE_PROTECTED_CONTENT);

    bool fromWindowLocal = false;
#ifdef SK_BUILD_FOR_ANDROID_FRAMEWORK
    fromWindowLocal = fromWindow;
#endif

    GrBackendTexture backendTexture =
            GrAHardwareBufferUtils::MakeBackendTexture(dContext,
                                                       hardwareBuffer,
                                                       bufferDesc.width,
                                                       bufferDesc.height,
                                                       &deleteImageProc,
                                                       &updateImageProc,
                                                       &deleteImageCtx,
                                                       isProtectedContent,
                                                       backendFormat,
                                                       true,
                                                       fromWindowLocal);
    if (!backendTexture.isValid()) {
        return nullptr;
    }

    SkColorType colorType =
            AHardwareBufferUtils::GetSkColorTypeFromBufferFormat(bufferDesc.format);

    // Will call deleteImageProc if SkSurface creation fails.
    sk_sp<SkSurface> surface = SkSurfaces::WrapBackendTexture(dContext,
                                                              backendTexture,
                                                              origin,
                                                              0,
                                                              colorType,
                                                              std::move(colorSpace),
                                                              surfaceProps,
                                                              deleteImageProc,
                                                              deleteImageCtx);

    return surface;
}

}  // namespace SkSurfaces

#endif
