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

#ifndef GrPerMonitorReporter_DEFINED
#define GrPerMonitorReporter_DEFINED

#include "hisysevent.h"
#include "include/private/SkNoncopyable.h"
#include <ctime>
#include <map>
#include <set>
#include <vector>
#include <mutex>

enum COUNTER_TYPE {
    COUNTER_1_UNDAER = -1,
    COUNTER_1_TO_3,
    COUNTER_3_TO_5,
    COUNTER_5_TO_8,
    COUNTER_8_OVER,
};
enum COUNTER_TIME_LIMIT {
    COUNTER_MS_1_TO_3 = 1000000,
    COUNTER_MS_3_TO_5 = 3000000,
    COUNTER_MS_5_TO_8 = 5000000,
    COUNTER_MS_8_OVER = 8000000,
};

class GrPerfMonitorReporter {
public:
    SK_API static GrPerfMonitorReporter& GetInstance();

    void reportTexturePerfEvent(const std::string& nodeName,
                                int32_t pid,
                                int32_t fMaxBytes,
                                int32_t fBudgetedBytes,
                                int64_t allocTime);

    SK_API void reportTextureStatsEvent();

    void updateTextureNode(const std::string& nodeName, int64_t duration);

    void recordTextureCache(const std::string& nodeName);

    SK_API void setCurrentBundleName(const std::string& bundleName);

    SK_API std::string getCurrentBundleName();
   
    SK_API static int64_t getCurrentTime();

    SK_API static int16_t getSplitRange(int64_t duration);

    SK_API static bool isOpenPerf();
private:
    std::map<std::string, std::vector<uint16_t>> fStatsTexture;

    std::set<std::string> fStatsCache;

    std::string fCurrentBundleName = "invalid";

    std::mutex mtx;
};
#endif
