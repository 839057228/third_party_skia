/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Draw area manager for vulkan api partial render extended function.
 * Create: 2025/05/13
 */

#include "src/gpu/ganesh/vk/GrVkDrawAreaManager.h"
#include "src/gpu/ganesh/surface/SkSurface_Ganesh.h"
#include "src/gpu/ganesh/Device.h"
#include "src/gpu/ganesh/GrRenderTargetProxy.h"

void GrVkDrawAreaManager::bindDrawingArea(SkSurface* surface, const std::vector<SkIRect>& skIRects) {
    if (!surface) {
        return;
    }

    auto gpuDevice = static_cast<SkSurface_Ganesh*>(surface)->getDevice();
    if (!gpuDevice) {
        return;
    }

    auto gpuDeviceProxy = gpuDevice->asGpuDevice()->targetProxy();
    if (!gpuDeviceProxy) {
        return;
    }

    SkAutoMutexExclusive lock(fMutex);
    fRtmap[gpuDeviceProxy->peekRenderTarget()] = skIRects;
}

std::vector<SkIRect>& GrVkDrawAreaManager::getDrawingArea(GrRenderTarget* rt) {
    SkAutoMutexExclusive lock(fMutex);
    std::map<GrRenderTarget*, std::vector<SkIRect>>::iterator iter = fRtmap.find(rt);
    if (iter != fRtmap.end()) {
        return iter->second;
    } else {
        static std::vector<SkIRect> emptyVec = {};
        return emptyVec;
    }
}

void GrVkDrawAreaManager::clearSurface(SkSurface* surface) {
    if (!surface) {
        return;
    }

    auto gpuDevice = static_cast<SkSurface_Ganesh*>(surface)->getDevice();
    if (!gpuDevice) {
        return;
    }

    auto gpuDeviceProxy = gpuDevice->asGpuDevice()->targetProxy();
    if (!gpuDeviceProxy) {
        return;
    }

    SkAutoMutexExclusive lock(fMutex);
    fRtmap.erase(gpuDeviceProxy->peekRenderTarget());
}

void GrVkDrawAreaManager::clearAll() {
    SkAutoMutexExclusive lock(fMutex);
    fRtmap.clear();
}