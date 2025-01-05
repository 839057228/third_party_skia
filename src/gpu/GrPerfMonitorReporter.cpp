/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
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

#include "src/gpu/GrPerfMonitorReporter.h"

#include <parameters.h>
#include "src/core/SkTraceEvent.h"

const int32_t COUNTER_SIZE = 4;
const int32_t CACHE_SIZE = 5;
const char* CPU_FLUSH = "CPU_FLUSH";

GrPerfMonitorReporter& GrPerfMonitorReporter::GetInstance() {
    static GrPerfMonitorReporter instance;
    return instance;
}

void GrPerfMonitorReporter::reportTexturePerfEvent(const std::string& nodeName,
                                                   int32_t pid,
                                                   int32_t fMaxBytes,
                                                   int32_t fBudgetedBytes,
                                                   int64_t allocTime) {
    if (!isOpenPerf() || nodeName.empty() || allocTime < COUNTER_MS_5_TO_8) {
        return;
    }
    std::string bundleName = getCurrentBundleName();
    bool clearCacheLastTime = false;
    {
        std::lock_guard<std::mutex> guard(mtx);
        if (fStatsCache.empty()) {
            clearCacheLastTime = false;
        } else {
            clearCacheLastTime = fStatsCache.find(nodeName) != fStatsCache.end();
        }
    }
    HITRACE_OHOS_NAME_FMT_ALWAYS("SubHealthEvent RS_NODE_TEXTURE [%s], [%s], [%lld]",
        bundleName.c_str(), nodeName.c_str(), allocTime);
    HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_NODE_TEXTURE",
        OHOS::HiviewDFX::HiSysEvent::EventType::FAULT, "PID", pid, "NODE_NAME", nodeName,
        "BUNDLE_NAME", bundleName, "TEXTURE_TIME", allocTime, "FMAX_BYTES", fMaxBytes,
        "FBUDGETED_BYTES", fBudgetedBytes, "CLEAR_CACHE", clearCacheLastTime,
        "TEXTURE_STATUS", CPU_FLUSH);
}

void GrPerfMonitorReporter::reportBlurPerfEvent(const std::string& nodeName,
                                                int32_t pid,
                                                uint16_t filterType,
                                                float blurRadius,
                                                int32_t width,
                                                int32_t height,
                                                int64_t blurTime) {
    if (!isOpenPerf() || nodeName.empty() || blurTime < COUNTER_MS_5_TO_8) {
        return;
    }
    std::string bundleName = getCurrentBundleName();
    HITRACE_OHOS_NAME_FMT_ALWAYS("SubHealthEvent RS_NODE_BLUR [%s], [%s], [%lld]",
        bundleName.c_str(), nodeName.c_str(), blurTime);
    HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_NODE_BLUR",
        OHOS::HiviewDFX::HiSysEvent::EventType::FAULT, "PID", pid, "BUNDLE_NAME", bundleName,
        "NODE_NAME", nodeName, "FILTER_TYPE", filterType, "BLUR_RADIUS", blurRadius,
        "BLUR_WIDTH", width, "BLUR_HEIGHT", height, "BLUR_TIME", blurTime,
        "BLUR_STATUS", CPU_FLUSH);
}

void GrPerfMonitorReporter::reportTextureStatsEvent() {
    std::string bundleName = getCurrentBundleName();
    std::map<std::string, std::vector<uint16_t>> uploadTexture;
    {
        std::lock_guard<std::mutex> guard(mtx);
        uploadTexture = fStatsTexture;
        fStatsTexture.clear();
        fStatsCache.clear();
    }
    for (const auto& node : uploadTexture) {
        HITRACE_OHOS_NAME_FMT_ALWAYS("SubHealthEvent RS_STATS_TEXTURE [%s], [%s]",
            bundleName.c_str(), node.first.c_str());
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_STATS_TEXTURE",
            OHOS::HiviewDFX::HiSysEvent::EventType::STATISTIC, "BUNDLE_NAME", bundleName,
            "NODE_NAME", node.first, "TEXTURE_TIME", node.second,
            "TEXTURE_STATUS", CPU_FLUSH);
    }
    uploadTexture.clear();
}

void GrPerfMonitorReporter::reportBlurStatsEvent()
{
    std::string bundleName = getCurrentBundleName();
    std::map<std::string, std::vector<uint16_t>> uploadBlur;
    {
        std::lock_guard<std::mutex> guard(mtx);
        uploadBlur = fStatsBlur;
        fStatsBlur.clear();
    }
    for (const auto& node : uploadBlur) {
        HITRACE_OHOS_NAME_FMT_ALWAYS("SubHealthEvent RS_STATS_BLUR [%s], [%s]",
            bundleName.c_str(), node.first.c_str());
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::GRAPHIC, "RS_STATS_BLUR",
            OHOS::HiviewDFX::HiSysEvent::EventType::STATISTIC, "BUNDLE_NAME", bundleName,
            "NODE_NAME", node.first, "BLUR_TIME", node.second, "BLUR_STATUS", CPU_FLUSH);
    }
    uploadBlur.clear();
}

void GrPerfMonitorReporter::updateTextureNode(const std::string& nodeName, int64_t duration) {
    if (!isOpenPerf() || nodeName.empty()) {
        return;
    }
    COUNTER_TYPE cType = static_cast<COUNTER_TYPE>(getSplitRange(duration));
    if (cType <= COUNTER_1_UNDAER) {
        return;
    }
    std::lock_guard<std::mutex> guard(mtx);
    if (fStatsTexture.find(nodeName) == fStatsTexture.end()) {
        fStatsTexture[nodeName] = std::vector<uint16_t>(COUNTER_SIZE, 0);
    }
    fStatsTexture[nodeName][cType]++;
}

void GrPerfMonitorReporter::updateBlurNode(const std::string& nodeName, int64_t duration) {
    if (!isOpenPerf() || nodeName.empty()) {
        return;
    }
    COUNTER_TYPE cType = static_cast<COUNTER_TYPE>(getSplitRange(duration));
    if (cType <= COUNTER_1_UNDAER) {
        return;
    }
    std::lock_guard<std::mutex> guard(mtx);
    if (fStatsBlur.find(nodeName) == fStatsBlur.end()) {
        fStatsBlur[nodeName] = std::vector<uint16_t>(COUNTER_SIZE, 0);
    }
    fStatsBlur[nodeName][cType]++;
}


void GrPerfMonitorReporter::recordTextureCache(const std::string& nodeName) {
    if (!isOpenPerf() || nodeName.empty()) {
        return;
    }
    std::lock_guard<std::mutex> guard(mtx);
    if (fStatsCache.size() >= CACHE_SIZE) {
        fStatsCache.erase(fStatsCache.begin());
    }
    fStatsCache.insert(nodeName);
}

void GrPerfMonitorReporter::setCurrentBundleName(const std::string& bundleName) {
    std::lock_guard<std::mutex> guard(mtx);
    fCurrentBundleName = bundleName;
}

std::string GrPerfMonitorReporter::getCurrentBundleName() {
    std::lock_guard<std::mutex> guard(mtx);
    return fCurrentBundleName;
}

int64_t GrPerfMonitorReporter::getCurrentTime() {
    if (!isOpenPerf()) {
        return 0;
    }
    timespec t = {};
    clock_gettime(CLOCK_MONOTONIC, &t);
    return int64_t(t.tv_sec) * 1000000000LL + t.tv_nsec; // 1000000000ns == 1s
}

int16_t GrPerfMonitorReporter::getSplitRange(int64_t duration) {
    if (duration < COUNTER_MS_1_TO_3) {
        return COUNTER_1_UNDAER;
    }
    if (duration < COUNTER_MS_3_TO_5) {
        return COUNTER_1_TO_3;
    }
    if (duration < COUNTER_MS_5_TO_8) {
        return COUNTER_3_TO_5;
    }
    if (duration < COUNTER_MS_8_OVER) {
        return COUNTER_5_TO_8;
    }
    return COUNTER_8_OVER;
}

bool GrPerfMonitorReporter::isOpenPerf() {
    static bool isOpenPerf =
        OHOS::system::GetParameter("const.logsystem.versiontype", "beta") == "beta" &&
        OHOS::system::GetParameter("const.product.devicetype", "phone") == "phone";
    return isOpenPerf;
}
