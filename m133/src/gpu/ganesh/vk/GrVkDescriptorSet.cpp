/*
* Copyright 2016 Google Inc.
*
* Use of this source code is governed by a BSD-style license that can be
* found in the LICENSE file.
*/

#include "gpu/ganesh/vk/GrVkDescriptorSet.h"

#include "gpu/ganesh/vk/GrVkDescriptorPool.h"
#include "gpu/ganesh/vk/GrVkGpu.h"
#include "gpu/ganesh/vk/GrVkResourceProvider.h"

GrVkDescriptorSet::GrVkDescriptorSet(GrVkGpu* gpu,
                                     VkDescriptorSet descSet,
                                     GrVkDescriptorPool* pool,
                                     GrVkDescriptorSetManager::Handle handle)
    : INHERITED(gpu)
    , fDescSet(descSet)
    , fPool(pool)
    , fHandle(handle) {
    fPool->ref();
}

void GrVkDescriptorSet::freeGPUData() const {
    fPool->unref();
}

void GrVkDescriptorSet::onRecycle() const {
    fGpu->resourceProvider().recycleDescriptorSet(this, fHandle);
}

