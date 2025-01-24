/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "include/gpu/vk/GrVkGraphicCoreTrace.h"
#include "src/gpu/vk/GrVkImage.h"

#include <parameters.h>

static thread_local GraphicCoreTrace::VkImageDfx CALLER_;

GraphicCoreTrace::VkImageDfx getThreadLocalVkImageDfx()
{
    return CALLER_;
}

bool GraphicCoreTrace::IsVkImageCoreTraceEnabled()
{
    static const bool dfxEnabled =
        std::atoi(OHOS::system::GetParameter("persist.sys.graphic.openVkImageCoreTrace", "0").c_str()) != 0;
    return dfxEnabled;
}

void GraphicCoreTrace::RecordCoreTrace(CoreFunction func_type)
{
    CALLER_.coretrace_.set(static_cast<int>(func_type));
}

void GraphicCoreTrace::VkImageDfx::Dump(std::stringstream& ss)
{
    ss << (" coretrace: " + coretrace_.to_string());
}

void GraphicCoreTrace::VkImageDfx::reset() {
    coretrace_.reset();
}

GraphicCoreTrace::VkImageDfx* GraphicCoreTrace::GenerateVkImageDfx()
{
    auto caller = new GraphicCoreTrace::VkImageDfx();
    *caller = CALLER_;
    CALLER_.reset();
    return caller;
}