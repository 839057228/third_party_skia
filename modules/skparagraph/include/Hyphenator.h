// Copyright (c) 2024 Huawei Device Co., Ltd. All rights reserved
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef THIRD_PARTY_SKIA_HYPHENATOR_H
#define THIRD_PARTY_SKIA_HYPHENATOR_H

#ifdef OHOS_SUPPORT
#include <memory>
#include <shared_mutex>
#include <cstring>
#include <unordered_map>

namespace skia {
namespace textlayout {
    struct HyphenatorData {
        const uint8_t* address{nullptr};
        FILE* filePointer{nullptr};
        size_t length{0};
    };

    class Hyphenator {
    public:
        static Hyphenator& getInstance()
        {
            static Hyphenator instance;
            return instance;
        }
        HyphenatorData getHyphenatorData(const std::string& locale);

    private:
        Hyphenator() = default;
        ~Hyphenator() = default;
        Hyphenator(const Hyphenator&) = delete;
        Hyphenator& operator=(const Hyphenator&) = delete;

        struct HyphenatorData {
            const uint8_t* address{nullptr};
            FILE* filePointer{nullptr};
            size_t length{0};
        };

        mutable std::shared_mutex mutex_;
        std::unordered_map<std::string, HyphenatorData> hyphMap;
    };

} // namespace textlayout
} // namespace skia
#endif
#endif  // THIRD_PARTY_SKIA_HYPHENATOR_H
