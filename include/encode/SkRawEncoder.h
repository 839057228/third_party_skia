#ifndef SkRawEncoder_DEFINED
#define SkRawEncoder_DEFINED

#include "include/encode/SkEncoder.h"
#include "include/codec/SkCodec.h"

class SkWStream;
class SkDngWriteStream;
class dng_host;
class dng_negative;

class SK_API SkRawEncoder : public SkEncoder
{
public:
    struct Options{};

    static bool Encode(SkWStream* dst, const SkPixmap& src, const Options& options, SkCodec::ExternalData* externalData);

    static std::unique_ptr<SkEncoder> Make(SkWStream* dst, const SkPixmap& src,
                                           const Options& options, SkCodec::ExternalData* externalData);

    ~SkRawEncoder();

protected: 
    bool onEncodeRows(int numRows) override;

private:
    SkRawEncoder(std::unique_ptr<SkDngWriteStream> dngStrem, const SkPixmap& src, SkCodec::ExternalData* externalData);

    std::unique_ptr<SkDngWriteStream> fDngStream;

    std::shared_ptr<dng_host>    fDngHost;
    std::shared_ptr<dng_negative> fDngNegative;
};

#endif