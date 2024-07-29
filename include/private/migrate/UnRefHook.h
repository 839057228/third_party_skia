/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include "include/gpu/GrDirectContext.h"
#include "src/core/SkTraceEvent.h"
#include "include/core/SkString.h"
#include <string>
#include <sstream>
#include <type_traits>

#define RELEASE_MIGRATE(RESOURCE) \
    static inline void SkSafeUnref(RESOURCE* obj) { \
        tryMigrate(obj); \
    }

class GrDirectContext;
class GrGpuResource;

struct GrIORefMock {
public:
    virtual ~GrIORefMock() = default;
    inline bool uniqeRef() const {return fRefCnt == 1; }
    inline bool uniqeCmdBufferRef() const{ return fCommandBufferUsageCnt == 1; }
    mutable std::atomic<int32_t> fRefCnt;
    mutable std::atomic<int32_t> fCommandBufferUsageCnt;
};

template<typename T>
struct NeedHook {
    static const bool value = false;
};

template<>
struct NeedHook <GrGpuResource> {
    static const bool value = true;
};

template<typename T, typename std::enable_if<!NeedHook<T>::value, T> :: type* = nullptr>
static inline void tryMigrate(T* obj) {
    if (obj) {
        obj->unref();
    }
}

template<typename T, typename std::enable_if<NeedHook<T>::value, T> :: type* = nullptr>
static inline void tryMigrate(T* obj) {
    if (obj->unique()) {
        auto ctx = obj->getContext();
        if (ctx != nullptr && ctx->canMigrate()) {
            ctx->onMigrateCallback([hold = obj] () { hold->_unref(); });
        } else {
            obj->_unref();
        }
    } else {
        obj->_unref();
    }
}

template<typename T, typename std::enable_if<!NeedHook<T>::value, T> :: type* = nullptr>
static inline void tryMigrate2(T* obj) {
    auto ctx = obj->getContext();
    if (ctx != nullptr && ctx ->canMigrate()) {
        ctx->onMigrateCallback([hold = obj] () { hold->_removeCommandBufferUsage(); });
    } else {
        obj->_removeCommandBufferUsage();
    }

}

template<typename T, typename std::enable_if<NeedHook<T>::value, T> :: type* = nullptr>
static inline void tryMigrate2(T* obj) {
    if (obj) {
        obj->_removeCommandBufferUsage();
    }
}