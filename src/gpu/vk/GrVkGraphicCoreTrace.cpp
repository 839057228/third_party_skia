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

namespace GraphicCoreTrace {

thread_local VkImageDfx VkImageCaller_;

bool IsVkImageCoreTraceEnabled()
{
    static const bool dfxEnabled =
        std::atoi(OHOS::system::GetParameter("persist.sys.graphic.openVkImageCoreTrace", "0").c_str()) != 0;
    return dfxEnabled;
}

void VkImageDfx::Dump(std::stringstream& ss)
{
    ss << (" coretrace: " + coretrace_.to_string());
}

void VkImageDfx::Reset()
{
    coretrace_.reset();
    nodeId_ = 0;
}

std::string VkImageDfx::BitsetToHex()
{
    static_assert(MAX_CORE_FUNCTION_TYPES%4==0,
        "MAX_CORE_FUNCTION_TYPES must be a multiple of 4.");
    std::string hexStr;
    unsigned int value;

    for (int i = MAX_CORE_FUNCTION_TYPES-1; i >= 0; i -= 4) {
        value = 0;
        for (int j = 0; j < 4; j++) {
            if (coretrace_[i-j]) {
                value |= (1<<j);
            }
        }
        if (value < 10) {
            hexStr = static_cast<char>('0' + value) + hexStr;
        } else {
            hexStr = static_cast<char>('A' + value - 10) + hexStr;
        }
    }
    return hexStr;
}

void RecordCoreTrace(int funcID)
{
    VkImageCaller_.coretrace_.set(funcID);
}

void RecordCoreTrace(int funcID, uint64_t nodeId)
{
    VkImageCaller_.coretrace_.set(funcID);
    VkImageCaller_.nodeId_ = nodeId;
}

void UnRecordCoreTrace(int funcID)
{
    VkImageCaller_.coretrace_.reset(funcID);
}

VkImageDfx* GenerateVkImageDfx()
{
    auto caller = new VkImageDfx();
    // *caller = VkImageCaller_;
    caller->coretrace_ = VkImageCaller_.coretrace_;
    caller->nodeId_ = VkImageCaller_.nodeId_;
    return caller;
}

void DestroyVkImageDfx(VkImageDfx* vkImageDfx)
{
    delete vkImageDfx;
}

}