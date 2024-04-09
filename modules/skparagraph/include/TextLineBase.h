// Copyright 2019 Google LLC.
#ifndef TextLineBase_DEFINED
#define TextLineBase_DEFINED

#include <stddef.h>
#include "RunBase.h"
#include "modules/skparagraph/include/DartTypes.h"

namespace skia {
namespace textlayout {

class TextLineBase {
public:
    virtual ~TextLineBase() = default;
    virtual size_t getGlyphCount() const = 0;
    virtual std::vector<std::unique_ptr<RunBase>> getGlyphRuns() const = 0;
    virtual SkRange<size_t> getTextRange() const = 0;
    virtual void paint(ParagraphPainter* painter, SkScalar x, SkScalar y) = 0;
};
}  // namespace textlayout
}  // namespace skia

#endif  // TextLineBase_DEFINED