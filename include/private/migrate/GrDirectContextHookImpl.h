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

#include <sstream>
#include <string>
#include <unistd.h>
#include "src/gpu/GrGpuResource.h"


bool GrDirectContext::canMigrate() const
{
    return fResourceRecyleHelper != nullptr && fResourceRecyleHelper->canMigrate();
}

void GrDirectContext::registerMigrateCallback(const MigrateFunc& func, bool force) const
{
    if (fResourceRecyleHelper == nullptr) {
        fResourceRecyleHelper = std::make_unique<ResourceRecyleHelper>();
    }
    fResourceRecyleHelper->migrate_ = func;
    fResourceRecyleHelper->forceMigrate_ = force;
}

void GrDirectContext::onMigrateCallback(const OnMigrateFunc& func) const
{
    if (fResourceRecyleHelper != nullptr) {
        fResourceRecyleHelper->migrate((void*)this, func);
    }
}

#ifdef SUBTREE_PARALLEL_DEBUG
void GrDirectContext::registerDebugCallback(const DebugCallback&  debug) const
{
    if (fResourceRecyleHelper == nullptr) {
        fResourceRecyleHelper = std::make_unique<ResourceRecyleHelper>();
    }
    fResourceRecyleHelper->debug_ = debug;
}

void GrDirectContext::onDebugCallback(GrGpuResource* res,int tag) const
{
    if (fResourceRecyleHelper == nullptr || fResourceRecyleHelper->debug_ == nullptr) {
        return;
    }
    if (tag == 1 || tag == 2) {
        if (fResourceRecyleHelper->tid_ != gettid()) {
            fResourceRecyleHelper->debug("ReleaseMigrate: FATAL ERROR");
        }
        return;
    }
    std::stringstream ss;
    generateLog(res, tag, ss);
    fResourceRecyleHelper->debug(ss.str());
}

void GrDirectContext::generateLog(GrGpuResource* res, int tag, std::stringstream& ss) const
{
    if (fResourceRecyleHelper == nullptr || fResourceRecyleHelper->debug_ == nullptr) {
        ss << "Normal Release";
        return;
    }
    switch(tag) {
        case 0:
            ss << "(M)";
            break;
        case 1:
            ss << "(~)";
            break;
        case 2:
            ss << "(~~)";
            break;
        default:
            break;
    }
    ss << fResourceRecyleHelper->canMigrate();
    ss << " src: " << gettid();
    ss << " dst: " << fResourceRecyleHelper->tid_;
    ss << " ReleaseMigrate: " << tag << " ";
    if (strcmp("Surface",res->getResourceType()) == 0) {
        auto sf = static_cast<GrSurface*>(res);
        ss << "|" << res->unique()
            << "|" << res->getResourceType() << "|"
            << "(" << sf->width() << ", " << sf->height() << ") " << sf->readOnly();
    }else{
        ss << "|" << res->unique();
            << "|" << res->getResourceType() << "|";
    }
    }
#endif
