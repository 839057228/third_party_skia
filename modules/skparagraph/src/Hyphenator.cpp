// Copyright (c) 2024 Huawei Device Co., Ltd. All rights reserved
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
#ifdef OHOS_SUPPORT
#include <sys/mman.h>
#include <sys/stat.h>

#include "log.h"
#include "modules/skparagraph/include/Hyphenator.h"

namespace skia
{
namespace textlayout
{

    struct HpbNamePair {
        const std::string filename;
        const std::string locale;
    };

    const HpbNamePair HPB_FILE_NAMES[] = {
        {"hyph-en-us.hpb", "en-us"}, // default
        {"hyph-ar.hpb", "ar"},
        {"hyph-bg.hpb", "bg"},
        {"hyph-bn.hpb", "bn"},
        {"hyph-cs.hpb", "cs"},
        {"hyph-da.hpb", "da"},
        {"hyph-de-1901.hpb", "de-1901"},
        {"hyph-el-monoton.hpb", "el-monoton"},
        {"hyph-en-gb.hpb", "en-gb"},
        {"hyph-es.hpb", "es"},
        {"hyph-et.hpb", "et"},
        {"hyph-fa.hpb", "fa"},
        {"hyph-fr.hpb", "fr"},
        {"hyph-hi.hpb", "hi"},
        {"hyph-hr.hpb", "hr"},
        {"hyph-hu.hpb", "hu"},
        {"hyph-id.hpb", "id"},
        {"hyph-it.hpb", "it"},
        {"hyph-lt.hpb", "lt"},
        {"hyph-lv.hpb", "lv"},
        {"hyph-mk.hpb", "mk"},
        {"hyph-nb.hpb", "nb"},
        {"hyph-nl.hpb", "nl"},
        {"hyph-pl.hpb", "pl"},
        {"hyph-ru.hpb", "ru"},
        {"hyph-sh-latn.hpb", "sh-latn"},
        {"hyph-sk.hpb", "sk"},
        {"hyph-sl.hpb", "sl"},
        {"hyph-sv.hpb", "sv"},
        {"hyph-th.hpb", "th"},
        {"hyph-tr.hpb", "tr"},
        {"hyph-uk.hpb", "uk"},
    };

    const uint8_t *mmapFile(const std::string &filePath, size_t &length, FILE *&filePointer)
    {
        filePointer = fopen(filePath.c_str(), "r");
        if (filePointer == nullptr) {
            fclose(filePointer);
            TEXT_LOGE("FATAL: %{public}d: %{public}s", errno, strerror(errno));
            return nullptr;
        }
        struct stat st;
        if (fstat(fileno(filePointer), &st) != 0) {
            fclose(filePointer);
            TEXT_LOGE("FATAL: fstat");
            return nullptr;
        }
        length = st.st_size;
        const uint8_t *address = static_cast<const uint8_t *>(
            mmap(NULL, length, PROT_READ, MAP_PRIVATE, fileno(filePointer), 0u));

        if (address == MAP_FAILED) {
            fclose(filePointer);
            TEXT_LOGE("FATAL: mmap");
            return nullptr;
        }
        return address;
    }

    int unmapFile(const uint8_t *address, size_t len, FILE *filePointer)
    {
        int result = munmap(((void *)address), len);
        if (result != 0) {
            TEXT_LOGE("FATAL: %{public}d: %{public}s", errno, strerror(errno));
        }
        if (fclose(filePointer) != 0) {
            TEXT_LOGE("FATAL: close");
        }
        return result;
    }

    const std::string &resolveHibFile(const std::string &locale)
    {
        for (auto &val : HPB_FILE_NAMES) {
            if (locale == val.locale) {
                return val.filename;
            }
        }
        return HPB_FILE_NAMES[0].filename;
    }

    const uint8_t *FontCollection::getHyphenatorData(const std::string &locale)
    {
        std::shared_lock<std::shared_mutex> readLock(mutex_);
        if (auto search = hyphMap.find(locale); search != hyphMap.end()) {
            TEXT_LOGE("## got hyphenator data for locale '%{public}s'", locale.c_str());
            return search->second.address;
        }
        std::string filename = "/system/usr/ohos_hyphen_data/" + resolveHibFile(locale);
        HyphenatorData data;
        data.length = 0;
        data.address = mmapFile(filename.c_str(), data.length, data.filePointer);
        if (data.address != nullptr && data.length > 0) {
            hyphMap.emplace(locale, data);
        }
        return data.address;
    }

} // namespace textlayout
} // namespace skia
#endif