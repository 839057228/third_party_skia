#include "include/encode/SkRawEncoder.h"
#include "src/codec/SkRawCodec.h"
#include "dng_area_task.h"
#include "dng_color_space.h"
#include "dng_errors.h"
#include "dng_exceptions.h"
#include "dng_host.h"
#include "dng_info.h"
#include "dng_memory.h"
#include "dng_render.h"
#include "dng_stream.h"
#include "dng_simple_image.h"
#include "include/private/SkEncodedInfo.h"
#include "dng_image_writer.h"
#include "include/core/SkStream.h"
#include "src/piex.h"
#include "dng_camera_profile.h"
#include "dng_file_stream.h"
#include "dng_negative.h"
#include "dng_preview.h"
#include <deque>
#include <vector>

class SkDngWriteStream : public dng_stream
{
public:
    SkDngWriteStream(SkWStream* dst): dataLineSize(dng_stream::kDefaultBufferSize), dstStream(dst)
    {
        startOffset = endOffset = 0;
    }

    virtual ~SkDngWriteStream(){}
  
protected:		
    virtual void DoWrite (const void *data, uint32_t count, uint64_t offset) override
    {
        if (!adjustWindowForOffset(offset, count))
        {
            return;
        }
        writeToBuffer(data, offset, count);
    }
    
    virtual uint64_t DoGetLength () override
    {
        return endOffset;
    }
	
    virtual void DoRead (void *data, uint32_t count, uint64_t offset) override
    {
        ThrowNotYetImplemented("DoRead operation not supported on SkDngWriteStream");
    }
	
    virtual void DoSetLength (uint64_t length) override
    {
        ThrowNotYetImplemented("DoSetLength operation not supported on SkDngWriteStream");
    }

public:
    size_t flush()
    {
        size_t flushSize = endOffset - startOffset;
        
        for(size_t i=0,tmpSize=0; i< flushSize; i += tmpSize)
        {
            tmpSize = (flushSize - tmpSize > dataLineSize ? dataLineSize : flushSize - tmpSize);
            
            auto iter = data.front();
            dstStream->write(iter.data(), tmpSize);           
            dstStream->flush();
            startOffset += tmpSize;                        

            if (tmpSize == dataLineSize || startOffset == endOffset)
            {
                data.pop_front();
            }
        }

        
        return flushSize;
    }    

protected:    
    bool adjustWindowForOffset(uint32_t offset, uint32_t count)
    {
        if (offset < startOffset)
        {
            return false;
        } 
        
        if (offset + count > endOffset)
        {            
            return scaleBuffer(startOffset, offset + count);
        }
        return true;
    }

    bool scaleBuffer(size_t newStartOffset, size_t newEndOffset)
    {
        if (newStartOffset < 0 || newEndOffset < newStartOffset)
            return false;

        int adjHead = calClosest(newStartOffset - startOffset, dataLineSize);
        int adjTail = calClosest(newEndOffset - endOffset, dataLineSize);

        for (; 0 != adjHead; adjHead < 0 ? adjHead++ : adjTail--)
        {
            if (adjHead < 0)
            {
                data.push_front(std::vector<uint8_t>(dataLineSize));
            }
            else
            {
                data.pop_front();
            }
        }

        for (; 0 != adjTail; adjTail < 0 ? adjTail++ : adjTail--)
        {
            if (adjTail < 0)
            {
                data.pop_back();
            }
            else
            {                    
                data.push_back(std::vector<uint8_t>(dataLineSize));
            }
        }
        return true;
    }

    size_t writeToBuffer(const void* data, size_t offset, size_t count)
    {
        int col, row;
        calculateWritePosition(offset, col, row);

        //copy
        uint8_t* tmpData = (uint8_t*)data;
        size_t tmpCount = count;
        size_t tmpRow = row;
        for (int i = 0; tmpCount > 0; i++)
        {
            void* realdata = getWriteAddress(col + i, tmpRow);
            size_t tmpSize = tmpCount > dataLineSize - tmpRow ? dataLineSize - tmpRow : tmpCount;

            memcpy(realdata, tmpData, tmpSize);

            tmpCount -= tmpSize;
            tmpData = tmpData + tmpSize;
            tmpRow = 0;
        }

        if (offset + count > endOffset)
        {
            endOffset = offset + count;
        }
        return count;
    }

protected:
    void calculateWritePosition(size_t offset, int& col, int& row)
    {
        size_t realOffset = offset - startOffset;

        col = (int)(realOffset / dataLineSize);
        row = (int)(realOffset % dataLineSize);
    }

    int calClosest(int n, size_t m)
    {
        if (n == 0) {
            return 0;
        }
        else if (n < 0) {
            return n / m - 1;
        }
        else {
            return (n-1) / m+1;           
        }
    }

    void* getWriteAddress(int col, int row)
    {
        return &data[col][row];
    }

private:
    std::deque<std::vector<uint8_t>>           data;
    size_t                                     dataLineSize;
    size_t                                     startOffset = 0;
    size_t                                     endOffset = 0;

private:
    SkWStream*                                 dstStream;
};


bool SkRawEncoder::Encode(SkWStream* dst, const SkPixmap& src, const Options& options, SkCodec::ExternalData* externalData)
{
    auto encoder = SkRawEncoder::Make(dst, src, options, externalData);
    return encoder.get() && encoder->encodeRows(src.height());
}

std::unique_ptr<SkEncoder> SkRawEncoder::Make(SkWStream* dst, const SkPixmap& src,
                                           const Options& options, SkCodec::ExternalData* externalData)
{
    std::unique_ptr<SkDngWriteStream> dngStream (new SkDngWriteStream(dst));

    return (static_cast<SkRawCodec::RawExternalData*>(externalData) != nullptr) 
        ? std::unique_ptr<SkRawEncoder>(new SkRawEncoder(std::move(dngStream), src, externalData)) 
        : nullptr;
}

SkRawEncoder::SkRawEncoder(std::unique_ptr<SkDngWriteStream> dngStrem, const SkPixmap& src, SkCodec::ExternalData* externalData)
    :SkEncoder(src, src.info().height()), fDngStream(std::move(dngStrem))
{
    SkRawCodec::RawExternalData* rawExternalData = static_cast<SkRawCodec::RawExternalData*>(externalData);

    fDngHost = rawExternalData->fDngHost;
    fDngNegative = rawExternalData->fDngNegative;  
}

SkRawEncoder::~SkRawEncoder(){}

bool SkRawEncoder::onEncodeRows(int numRows)
{    
    dng_preview_list previewList;
    dng_date_time_info dateTimeInfo;

    CurrentDateTimeAndZone(dateTimeInfo);    
 
    for (uint32 previewIndex = 0; previewIndex < 2; previewIndex++)
    {
        if (fDngNegative->RawJPEGImage() != NULL && previewIndex > 0)
        {
            break;
        }

        AutoPtr<dng_image> previewImage;
        dng_render render(*fDngHost, *fDngNegative);
        render.SetFinalSpace(fDngNegative->IsMonochrome() ? dng_space_GrayGamma22::Get()	: dng_space_sRGB::Get());
        render.SetFinalPixelType(ttByte);
        render.SetMaximumSize(previewIndex == 0 ? 256 : 1024);
        previewImage.Reset(render.Render());

        AutoPtr<dng_preview> preview;

        if ((fDngNegative->RawJPEGImage() != nullptr) || (previewIndex > 0))
        {
            dng_jpeg_preview* jpegPreview = new dng_jpeg_preview;
            int32 quality = (previewIndex == 0 ? 8 : 5);
            dng_image_writer writer;
            writer.EncodeJPEGPreview(*fDngHost, *previewImage, *jpegPreview, quality);            
            jpegPreview->fInfo.fColorSpace = previewImage->Planes() == 1 ? previewColorSpace_GrayGamma22 : previewColorSpace_sRGB;
            preview.Reset(jpegPreview);            
        }
        else
        {
            dng_image_preview* imagePreview = new dng_image_preview;
            imagePreview->fImage.Reset(previewImage.Release());
            imagePreview->fInfo.fColorSpace = imagePreview->fImage->Planes() == 1 ? previewColorSpace_GrayGamma22 : previewColorSpace_sRGB;
            preview.Reset(imagePreview);
        }

        preview->fInfo.fApplicationName.Set("skia");
        preview->fInfo.fApplicationVersion.Set("1.0");
        preview->fInfo.fSettingsName.Set("Default");
        preview->fInfo.fDateTime = dateTimeInfo.Encode_ISO_8601();
        previewList.Append(preview);
    }

    dng_image_writer writer;
    try {
        writer.WriteDNG(*fDngHost, *fDngStream, *fDngNegative, &previewList, dngVersion_Current);
        fDngStream->flush();
    }
    catch (const dng_exception&) {
        SkDebugf("error WriteDNG dng_exception");
        return false;
    }
    catch (const std::exception& e) {
        SkDebugf("error WriteDNG std_exception");
        return false;
    }
    catch (...) {
        SkDebugf("error WriteDNG unknow");
        return false;
    }

    return true;
}