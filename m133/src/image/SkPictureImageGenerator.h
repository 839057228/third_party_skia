/*
 * Copyright 2023 Google LLC
 *
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#ifndef SkPictureImageGenerator_DEFINED
#define SkPictureImageGenerator_DEFINED

#include "core/SkImageGenerator.h"
#include "core/SkMatrix.h"
#include "core/SkPaint.h"
#include "core/SkPicture.h"
#include "core/SkRefCnt.h"
#include "core/SkSurfaceProps.h"
#include "src/base/SkTLazy.h"

#include <cstddef>

struct SkImageInfo;

class SkPictureImageGenerator : public SkImageGenerator {
public:
    SkPictureImageGenerator(const SkImageInfo&, sk_sp<SkPicture>, const SkMatrix*,
                            const SkPaint*, const SkSurfaceProps&);

protected:
    bool onGetPixels(const SkImageInfo&, void* pixels, size_t rowBytes, const Options&) override;

private:
    sk_sp<SkPicture>     fPicture;
    SkMatrix             fMatrix;
    SkTLazy<SkPaint>     fPaint;
    const SkSurfaceProps fProps;

    friend class SkImage_Picture;
};

#endif
