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
#include <unistd.h>
#include <string>

static inline ThreadTag GetThreadTag()
{
    return gettid();
}

class SK_API ResourceRecyleHelper {
public:
    ResourceRecyleHelper();
    ~ResourceRecyleHelper();
    void migrate(void* ctx, const OnMigrateFunc& func);
    void debug(const std::string& debug);
    bool canMigrate();
    ThreadTag getThreadTag();

private:
    MigrateFunc migrate_;
    DebugCallback debug_;
    bool forceMigrate_;
    const ThreadTag tid_;

    friend class GrDirectContext;
 };


ResourceRecyleHelper::ResourceRecyleHelper()
    : migrate_(nullptr), debug_(nullptr), tid_(GetThreadTag())
{
}

ResourceRecyleHelper::~ResourceRecyleHelper() = default;

inline void ResourceRecyleHelper::migrate(void* ctx, const OnMigrateFunc& func)
{
    if (migrate_ == nullptr) {
        func();
    } else {
        migrate_(ctx, func);
    }
}

inline void ResourceRecyleHelper::debug(const std::string& debug)
{
    if (debug_ != nullptr) {
        debug_(debug);
    }
}

inline bool ResourceRecyleHelper::canMigrate()
{
    return migrate_ != nullptr && (forceMigrate_ || tid_ != GetThreadTag());
}

inline int ResourceRecyleHelper::getThreadTag()
{
    return tid_;
}