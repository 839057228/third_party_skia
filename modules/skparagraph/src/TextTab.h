/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.. All rights reserved.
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

#ifndef SKPARAGRAPH_SRC_TEXT_TAB_H
#define SKPARAGRAPH_SRC_TEXT_TAB_H

#include <string>
#include "include/ParagraphStyle.h"
#include "include/core/SkSpan.h"
#include "modules/skparagraph/src/TextLine.h"
#include "modules/skparagraph/src/TextWrapper.h"

namespace skia {
namespace textlayout {
class TextTab {
public:
    void init(SkScalar maxWidth, Cluster* endOfClusters)
    {
        fMaxWidth = maxWidth;
        fEndOfClusters = endOfClusters;
        fMaxTabIndex = (fTabPosition == 0) ? 0 : fMaxWidth / fTabPosition;

        if (fTabAlignMode <= TextAlign::kEnd) {
            fTextTabFuncs = &(fTextTabFuncsTable[static_cast<size_t>(fTabAlignMode)]);
        }
    }

    bool processTab(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
    {
        if ((fTextTabFuncs != nullptr) && (this->fTextTabFuncs->processTabFunc != nullptr)) {
            return (this->*(fTextTabFuncs->processTabFunc))(words, clusters, currentCluster, totalFakeSpacing);
        }
        return false;
    }
    bool processEndofWord(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
    {
        if ((fTextTabFuncs != nullptr) && (this->fTextTabFuncs->processEndofWordFunc != nullptr)) {
            return (this->*(fTextTabFuncs->processEndofWordFunc))(words, clusters, currentCluster, totalFakeSpacing);
        }
        return false;
    }
    bool processEndofLine(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
    {
        if ((fTextTabFuncs != nullptr) && (this->fTextTabFuncs->processEndofLineFunc != nullptr)) {
            return (this->*(fTextTabFuncs->processEndofLineFunc))(words, clusters, currentCluster, totalFakeSpacing);
        }
        return false;
    }
    bool processCluster(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
    {
        if ((fTextTabFuncs != nullptr) && (this->fTextTabFuncs->processClusterFunc != nullptr)) {
            return (this->*(fTextTabFuncs->processClusterFunc))(words, clusters, currentCluster, totalFakeSpacing);
        }
        return false;
    }

    SkScalar getTabShift()
    {
        return fTabShift - fTabWidth;
    }

    TextTab(TextAlign alignment, SkScalar location)
        : fTabAlignMode(alignment), fTabPosition(location) {}

    explicit TextTab(const TextTabs& other)
        : fTabAlignMode(other.alignment_), fTabPosition(other.location_) {}

    SkScalar getTabPosition()
    {
        return fTabPosition;
    }

    TextAlign getTabAlignMode()
    {
        return fTabAlignMode;
    }

private:
    TextAlign fTabAlignMode = TextAlign::kCenter;
    SkScalar fTabPosition = 200.0;
    bool fShiftFlag = false;
    SkScalar fTabStartPos = 0.0;
    SkScalar fTabEndPos = 0.0;
    SkScalar fTabWidth = 0.0;
    SkScalar fTabShift = 0.0;
    int fTabIndex = 0;
    int fMaxTabIndex = 0;
    Cluster* fTabBlockStart = nullptr;
    Cluster* fTabBlockEnd = nullptr;
    Cluster* fEndOfClusters = nullptr;
    SkScalar fMaxWidth;

    bool leftAlignProcessTab(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool leftAlignProcessEndofWord(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool leftAlignProcessEndofLine(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool leftAlignProcessCluster(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);

    bool rightAlignProcessTab(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool rightAlignProcessEndofWord(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool rightAlignProcessEndofLine(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool rightAlignProcessCluster(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);

    bool centerAlignProcessTab(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool centerAlignProcessEndofWord(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool centerAlignProcessEndofLine(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);
    bool centerAlignProcessCluster(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing);

    using TextTabFunc = bool (TextTab::*)(TextWrapper::TextStretch, TextWrapper::TextStretch, Cluster*, SkScalar);
    struct TextTabFuncs {
        TextTabFunc processTabFunc;
        TextTabFunc processEndofWordFunc;
        TextTabFunc processEndofLineFunc;
        TextTabFunc processClusterFunc;
    };
    constexpr static size_t textAlignCount = static_cast<size_t>(TextAlign::kEnd) + 1;
    TextTabFuncs fTextTabFuncsTable[textAlignCount] = {
        {
            &TextTab::leftAlignProcessTab,
            &TextTab::leftAlignProcessEndofWord,
            &TextTab::leftAlignProcessEndofLine,
            &TextTab::leftAlignProcessCluster
        },
        {
            &TextTab::rightAlignProcessTab,
            &TextTab::rightAlignProcessEndofWord,
            &TextTab::rightAlignProcessEndofLine,
            &TextTab::rightAlignProcessCluster
        },
        {
            &TextTab::centerAlignProcessTab,
            &TextTab::centerAlignProcessEndofWord,
            &TextTab::centerAlignProcessEndofLine,
            &TextTab::centerAlignProcessCluster
        },
    };
    TextTabFuncs* fTextTabFuncs = nullptr;
};
}  // namespace textlayout
}  // namespace skia

#endif  // SKPARAGRAPH_SRC_TEXT_TAB_H