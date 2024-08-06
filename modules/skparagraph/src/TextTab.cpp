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

#include "modules/skparagraph/src/ParagraphImpl.h"
#include "modules/skparagraph/src/TextTab.h"

namespace skia {
namespace textlayout {

bool TextTab::leftAlignProcessTab(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if (fShiftFlag) {
        if (leftAlignProcessEndofWord(words, clusters, currentCluster, totalFakeSpacing)) {
            return true;
        }
    }

    fShiftFlag = true;
    fTabStartPos = words.width() + clusters.width() + totalFakeSpacing;
    do {
        fTabIndex++;
    } while (fTabPosition * fTabIndex < fTabStartPos + fTabShift - currentCluster->width());

    fTabShift = fTabPosition * fTabIndex - fTabStartPos;

    SkDebugf("ZYDBG_SK: TextTab::processTab, fTabStartPos = %f, fTabWidth = %f, fTabIndex = %d, fTabShift = %f", 
        fTabStartPos, currentCluster->width(), fTabIndex, fTabShift);

    return false;
}

bool TextTab::leftAlignProcessEndofWord(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if (!fShiftFlag) {
        return false;
    }

    if (fTabIndex > fMaxTabIndex) {
        SkDebugf("ZYDBG_SK: TextTab::processTab, Break! fTabIndex = %d", fTabIndex);
        return true;
    }

    if (!fTabBlockStart) {
        fTabBlockStart = clusters.startCluster();
    }
    fTabBlockEnd = currentCluster;

    for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
        clusterTmp->run().addOffset(clusterTmp, fTabShift);

        SkDebugf("ZYDBG_SK: TextTab::processEndofWord, currentCluster[%c], shift %f", 
            clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
    }

    fTabBlockStart = nullptr;
    fTabBlockEnd = nullptr;
    return false;
}

bool TextTab::leftAlignProcessEndofLine(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    return false;
}

bool TextTab::leftAlignProcessCluster(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    return false;
}

bool TextTab::rightAlignProcessTab(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if (!fShiftFlag) {
        fShiftFlag = true;
        fTabIndex++;
        fTabStartPos = words.width() + clusters.width() + totalFakeSpacing;
        fTabWidth = currentCluster->width();
        return false;
    }

    if (!fTabBlockStart) {
        fTabBlockStart = clusters.startCluster();
    }
    fTabBlockEnd = currentCluster;

    fTabEndPos = words.width() + clusters.width() + totalFakeSpacing - fTabWidth;
    SkDebugf("ZYDBG_SK: TextTab::processTab, words.width() = %f, clusters.width() = %f, totalFakeSpacing = %f, fTabIndex = %d, fTabShift = %f", 
        words.width(), clusters.width(), totalFakeSpacing, fTabIndex, fTabShift);

    while (fTabPosition * fTabIndex < fTabStartPos - fTabWidth) {
        fTabIndex++;
    }
    if (fTabIndex > fMaxTabIndex) {
        SkDebugf("ZYDBG_SK: TextTab::processTab, Break! fTabIndex = %d", fTabIndex);
        return true;
    }
    if (fTabPosition * fTabIndex > fTabEndPos + fTabShift - fTabWidth) {
        fTabShift = fTabPosition * fTabIndex - fTabEndPos;
    } else {
        fTabShift = fTabShift - fTabWidth;
    }

    SkDebugf("ZYDBG_SK: TextTab::processTab, currentCluster = tab, width() = %f, fTabEndPos = %f, i = %d, fTabShift = %f", 
        fTabWidth, fTabEndPos, fTabIndex, fTabShift);

    if (!fTabBlockStart) {
        fTabBlockStart = clusters.startCluster();
    }
    fTabBlockEnd = currentCluster;

    for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
        clusterTmp->run().addOffset(clusterTmp, fTabShift);

        SkDebugf("ZYDBG_SK: TextTab::processTab, currentCluster[%c], shift %f", 
            clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
    }

    fTabBlockStart = nullptr;
    fTabBlockEnd = nullptr;
    fTabIndex++;
    fTabStartPos = fTabEndPos + fTabWidth;

    return false;
}

bool TextTab::rightAlignProcessEndofWord(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    SkDebugf("ZYDBG_SK: TextTab::processEndofWord, fShiftFlag = %d", fShiftFlag);
    if (!fShiftFlag) {
        return false;
    }

    if (currentCluster + 1 == fEndOfClusters) {
        fTabEndPos = words.width() + clusters.width() + totalFakeSpacing;

        while (fTabPosition * fTabIndex < fTabStartPos - fTabWidth) {
            fTabIndex++;
        }
        if (fTabIndex > fMaxTabIndex) {
            SkDebugf("ZYDBG_SK: TextTab::processEndofWord, Break! fTabIndex = %d", fTabIndex);
            return true;
        }
        if (fTabPosition * fTabIndex > fTabEndPos + fTabShift - fTabWidth) {
            fTabShift = fTabPosition * fTabIndex - fTabEndPos;
        } else {
            fTabShift = fTabShift - fTabWidth;
        }

        SkDebugf("ZYDBG_SK: TextTab::processEndofWord, endOfClusters, fTabEndPos = %f, i = %d, fTabShift = %f, clusters.width = %f", 
            fTabEndPos, fTabIndex, fTabShift, clusters.width());

        if (!fTabBlockStart) {
            fTabBlockStart = clusters.startCluster();
        }
        fTabBlockEnd = currentCluster;
        for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
            clusterTmp->run().addOffset(clusterTmp, fTabShift);

            SkDebugf("ZYDBG_SK: TextTab::processEndofWord, currentCluster[%c], shift %f", 
                clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
        }

        return false;
    }

    SkScalar tabEndPosTmp = words.width() + clusters.width() + totalFakeSpacing;
    while (fTabPosition * fTabIndex < fTabStartPos - fTabWidth + fTabShift) {
        fTabIndex++;
    }
    if (fTabIndex > fMaxTabIndex) {
        SkDebugf("ZYDBG_SK: TextTab::processEndofWord, Break! fTabIndex = %d", fTabIndex);

        if (fTabBlockStart) {
            fTabShift = fTabPosition * fTabIndex - fTabEndPos;
            for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
                clusterTmp->run().addOffset(clusterTmp, fTabShift);

                SkDebugf("ZYDBG_SK: TextTab::processEndofWord, currentCluster[%c], shift %f", 
                    clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
            }
        }
        return true;
    }

    fTabEndPos = tabEndPosTmp;

    if (!fTabBlockStart) {
        fTabBlockStart = clusters.startCluster();
    }
    fTabBlockEnd = currentCluster;

    SkDebugf("ZYDBG_SK: TextTab::processEndofWord, fTabBlockStart = %c, fTabBlockEnd = %c", 
        fTabBlockStart->owner()->text(fTabBlockStart->textRange())[0], fTabBlockEnd->owner()->text(fTabBlockEnd->textRange())[0]);

    if (currentCluster->isHardBreak()) {
        fTabEndPos -= currentCluster->width();
        return rightAlignProcessEndofLine(words, clusters, currentCluster, totalFakeSpacing);
    }

    return false;
}

bool TextTab::rightAlignProcessEndofLine(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if (!fShiftFlag) {
        return false;
    }

    if (fTabBlockStart) {
        if ((fTabPosition * fTabIndex > fTabEndPos + fTabShift - fTabWidth)) {
            fTabShift = fTabPosition * fTabIndex - fTabEndPos;
        } else {
            fTabShift = fTabShift - fTabWidth;
        }

        SkDebugf("ZYDBG_SK: TextTab::processEndofLine, fTabStartPos = %f, fTabEndPos = %f, fTabIndex = %d",
            fTabStartPos, fTabEndPos, fTabIndex);

        for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
            clusterTmp->run().addOffset(clusterTmp, fTabShift);

            SkDebugf("ZYDBG_SK: TextTab::processEndofLine, currentCluster[%c], shift %f", 
                clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
        }
    }

    return false;
}

bool TextTab::rightAlignProcessCluster(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if ((!fShiftFlag) || (currentCluster->getOwner()->getWordBreakType() != WordBreakType::BREAK_ALL)) {
        return false;
    }

    SkScalar tabEndPosTmp = words.width() + clusters.width() + totalFakeSpacing;
    while (fTabPosition * fTabIndex < fTabStartPos - fTabWidth + fTabShift) {
        fTabIndex++;
    }

    SkDebugf("ZYDBG_SK: TextTab::processCluster, fTabStartPos = %f, tabEndPosTmp = %f, fTabIndex = %d", 
        fTabStartPos, tabEndPosTmp, fTabIndex);

    if ((fTabIndex > fMaxTabIndex) ||
        ((fTabIndex == fMaxTabIndex - 1) && (tabEndPosTmp - fTabWidth + fTabShift > fTabPosition * fTabIndex))) {
        SkDebugf("ZYDBG_SK: TextTab::processCluster, Break! fTabIndex = %d", fTabIndex);

        if (fTabBlockStart) {
            fTabShift = fTabPosition * fTabIndex - (tabEndPosTmp - fTabWidth);
            for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
                clusterTmp->run().addOffset(clusterTmp, fTabShift);

                SkDebugf("ZYDBG_SK: TextTab::processCluster, currentCluster[%c], shift %f", 
                    clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
            }
        }
        return true;
    }

    fTabEndPos = tabEndPosTmp;
    if (!fTabBlockStart) {
        fTabBlockStart = clusters.startCluster();
    }
    fTabBlockEnd = currentCluster;

    return false;
}

bool TextTab::centerAlignProcessTab(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if (!fShiftFlag) {
        fShiftFlag = true;
        fTabIndex++;
        fTabStartPos = words.width() + clusters.width() + totalFakeSpacing;
        fTabWidth = currentCluster->width();
        return false;
    }

    fTabEndPos = words.width() + clusters.width() + totalFakeSpacing - currentCluster->width();
    SkDebugf("ZYDBG_SK: TextTab::processTab, words.width() = %f, clusters.width() = %f, totalFakeSpacing = %f, fTabIndex = %d, fTabShift = %f", 
        words.width(), clusters.width(), totalFakeSpacing, fTabIndex, fTabShift);

    while (fTabPosition * fTabIndex < fTabStartPos - fTabWidth + fTabShift) {
        fTabIndex++;
    }
    if (fTabIndex > fMaxTabIndex) {
        SkDebugf("ZYDBG_SK: TextTab::processTab, Break! fTabIndex = %d", fTabIndex);
        return true;
    }
    if (fTabPosition * fTabIndex > (fTabStartPos + (fTabEndPos - fTabStartPos) / 2) + fTabShift - currentCluster->width()) {
        fTabShift = fTabPosition * fTabIndex - (fTabStartPos + (fTabEndPos - fTabStartPos) / 2);
    } else {
        fTabShift = fTabShift - currentCluster->width();
    }

    SkDebugf("ZYDBG_SK: TextTab::processTab, currentCluster = tab, width() = %f, fTabStartPos = %f, fTabEndPos = %f, fTabIndex = %d, fTabShift = %f", 
        currentCluster->width(), fTabStartPos, fTabEndPos, fTabIndex, fTabShift);

    if (!fTabBlockStart) {
        fTabBlockStart = clusters.startCluster();
    }
    fTabBlockEnd = currentCluster;

    for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
        clusterTmp->run().addOffset(clusterTmp, fTabShift);

        SkDebugf("ZYDBG_SK: TextTab::processTab, currentCluster[%c], shift %f", 
            clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
    }

    fTabBlockStart = nullptr;
    fTabBlockEnd = nullptr;
    fTabIndex++;
    fTabStartPos = fTabEndPos + fTabWidth;

    return false;
}

bool TextTab::centerAlignProcessEndofWord(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if (!fShiftFlag) {
        return false;
    }

    if (currentCluster + 1 == fEndOfClusters) {
        SkDebugf("ZYDBG_SK: TextTab::processEndofWord, endOfClusters");

        fTabEndPos = words.width() + clusters.width() + totalFakeSpacing;

        while (fTabPosition * fTabIndex < fTabStartPos - fTabWidth + fTabShift) {
            fTabIndex++;
        }
        if (fTabIndex > fMaxTabIndex) {
            SkDebugf("ZYDBG_SK: TextTab::processEndofWord, Break! fTabIndex = %d", fTabIndex);
            return true;
        }
        if (fTabPosition * fTabIndex > fTabStartPos + (fTabEndPos - fTabStartPos) / 2 + fTabShift - fTabWidth) {
            fTabShift = fTabPosition * fTabIndex - (fTabStartPos + (fTabEndPos - fTabStartPos) / 2);
        } else {
            fTabShift = fTabShift - fTabWidth;
        }

        SkDebugf("ZYDBG_SK: TextTab::processEndofWord, endOfClusters, fTabEndPos = %f, i = %d, fTabShift = %f, clusters.width = %f", 
            fTabEndPos, fTabIndex, fTabShift, clusters.width());

        if (!fTabBlockStart) {
            fTabBlockStart = clusters.startCluster();
        }
        fTabBlockEnd = currentCluster;
        for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
            clusterTmp->run().addOffset(clusterTmp, fTabShift);

            SkDebugf("ZYDBG_SK: TextTab::processEndofWord, currentCluster[%c], shift %f", 
                clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
        }

        return false;
    }

    SkScalar tabEndPosTmp = words.width() + clusters.width() + totalFakeSpacing;
    while (fTabPosition * fTabIndex < fTabStartPos - fTabWidth + fTabShift) {
        fTabIndex++;
    }
    if ((fTabIndex > fMaxTabIndex) || ((tabEndPosTmp - fTabStartPos) / 2 > fMaxWidth - fTabPosition * fTabIndex)) {
        SkDebugf("ZYDBG_SK: TextTab::processEndofWord, Break! fTabIndex = %d", fTabIndex);

        if (fTabBlockStart) {
            fTabShift = fTabPosition * fTabIndex - (fTabStartPos + (fTabEndPos - fTabStartPos) / 2);
            for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
                clusterTmp->run().addOffset(clusterTmp, fTabShift);

                SkDebugf("ZYDBG_SK: TextTab::processEndofWord, currentCluster[%c], shift %f", 
                    clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
            }
        }
        return true;
    }

    fTabEndPos = tabEndPosTmp;

    if (!fTabBlockStart) {
        fTabBlockStart = clusters.startCluster();
    }
    fTabBlockEnd = currentCluster;

    SkDebugf("ZYDBG_SK: TextTab::processEndofWord, fTabBlockStart = %c, fTabBlockEnd = %c, fTabIndex = %d", 
        fTabBlockStart->owner()->text(fTabBlockStart->textRange())[0], fTabBlockEnd->owner()->text(fTabBlockEnd->textRange())[0], fTabIndex);
    
    if (currentCluster->isHardBreak()) {
        fTabEndPos -= currentCluster->width();
        return centerAlignProcessEndofLine(words, clusters, currentCluster, totalFakeSpacing);
    }

    return false;
}

bool TextTab::centerAlignProcessEndofLine(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if (!fShiftFlag) {
        return false;
    }

    if (fTabBlockStart) {
        if ((fTabPosition * fTabIndex > fTabStartPos + (fTabEndPos - fTabStartPos) / 2 + fTabShift - fTabWidth)) {
            fTabShift = fTabPosition * fTabIndex - (fTabStartPos + (fTabEndPos - fTabStartPos) / 2);
        } else {
            fTabShift = fTabShift - fTabWidth;
        }

        SkDebugf("ZYDBG_SK: TextTab::processEndofLine, fTabStartPos = %f, fTabEndPos = %f, fTabIndex = %d",
            fTabStartPos, fTabEndPos, fTabIndex);

        for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
            clusterTmp->run().addOffset(clusterTmp, fTabShift);

            SkDebugf("ZYDBG_SK: TextTab::processEndofLine, currentCluster[%c], shift %f", 
                clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
        }
    }

    return false;
}

bool TextTab::centerAlignProcessCluster(TextWrapper::TextStretch words, TextWrapper::TextStretch clusters, Cluster* currentCluster, SkScalar totalFakeSpacing)
{
    if ((!fShiftFlag) || (currentCluster->getOwner()->getWordBreakType() != WordBreakType::BREAK_ALL)) {
        return false;
    }

    SkScalar tabEndPosTmp = words.width() + clusters.width() + totalFakeSpacing;
    while (fTabPosition * fTabIndex < fTabStartPos - fTabWidth + fTabShift) {
        fTabIndex++;
    }

    SkDebugf("ZYDBG_SK: TextTab::processCluster, fTabStartPos = %f, tabEndPosTmp = %f, fTabIndex = %d", 
        fTabStartPos, tabEndPosTmp, fTabIndex);

    if ((fTabIndex > fMaxTabIndex) || ((tabEndPosTmp - fTabStartPos) / 2 > fMaxWidth - fTabPosition * fTabIndex)) {
        SkDebugf("ZYDBG_SK: TextTab::processCluster, Break! fTabIndex = %d", fTabIndex);

        if (fTabBlockStart) {
            fTabShift = fTabPosition * fTabIndex - (fTabStartPos + (fTabEndPos - fTabStartPos) / 2);
            for (auto clusterTmp = fTabBlockStart; clusterTmp <= fTabBlockEnd; ++clusterTmp) {
                clusterTmp->run().addOffset(clusterTmp, fTabShift);

                SkDebugf("ZYDBG_SK: TextTab::processCluster, currentCluster[%c], shift %f", 
                    clusterTmp->owner()->text(clusterTmp->textRange())[0], fTabShift);
            }
        }
        return true;
    }

    fTabEndPos = tabEndPosTmp;
    if (!fTabBlockStart) {
        fTabBlockStart = clusters.startCluster();
    }
    fTabBlockEnd = currentCluster;

    return false;
}

}  // namespace textlayout
}  // namespace skia