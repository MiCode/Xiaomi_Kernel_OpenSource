/* Copyright (C) 2022-2023 XiaoMi, Inc. */

#ifndef JPEGUTILS_H
#define JPEGUTILS_H

#include <stdint.h>
#include <vector>

namespace jpegxring {

enum class ImageFormat {
    InValid = 0,
    YUV420NV12,
    YUV420NV12MP,
    YUV420NV21,
    YUV420NV21MP,
    ARGB8888,
    ABGR8888,
    RGBA8888,
    BGRA8888,
    JPEG,
    YUV422YUYV,
    YUV422UYVY,
    YUV422NV16,
    Y8,

    Y10,
    YUV420P010,
    YUV420P010NV21,
    ABGR2101010,
    ARGB2101010,
    BGRA1010102,
    RGBA1010102,
    HEIF,

    YUV444,
};

enum class ColorSpace {
    InValid = 0,
    ColorSpace_Rec601,
    ColorSpace_Rec601_L,
    ColorSpace_Rec709,
    ColorSpace_Rec709_L,
    ColorSpace_BT2020,
    ColorSpace_BT2020_L,
    ColorSpace_DCI_P3,
};

enum class RotationAngle {
    Rotation0Degrees = 0,
    Rotation90Degrees = 90,
    Rotation180Degrees = 180,
    Rotation270Degrees = 270,
};

enum class JpegStatus {
    OK = 0,
    HardwareError = -1,
    HardwareTimeOut = -2,
    ParamError = -3,
    BufferError = -4,
    StateError = -5,
    ThreadTimeOut = -6,
    BufferSizeError = -7,
    ThumbBufSizeError = -8,
    UnKnownError = -10,
};

struct BufferData {
    int32_t bufFd;
    size_t offset;
    size_t size;
    size_t bytesUsed;
};

struct AfbcParam {
    bool afbcEnable;
    uint8_t yuvTrans;
    uint8_t blockType;
    uint8_t blockSplit;
};

struct JpegScaleConfig {
    bool scaleEnable;
    bool cropEnable;
    uint32_t outputWidth;
    uint32_t outputHeight;
    uint32_t hOffset;
    uint32_t vOffset;
    uint32_t cropWidth;
    uint32_t cropHeight;
};

struct JpegQuantTable {
    uint8_t lumaTable[64];
    uint8_t chromaTable[64];
};

enum class JpegThumbFormat {
    THUMB_INVALID = 0,
    THUMB_JPEG,
    THUMB_PALETTE_RGB8,
    THUMB_RGB24,
};

struct JpegThumb {
    JpegThumbFormat format;
    uint32_t width;
    uint32_t height;
    BufferData* buffer;
};

struct ImageBufferProperty {
    ImageFormat format;
    ColorSpace colorSpace;
    uint32_t width;
    uint32_t height;
    uint32_t planesNum;
    uint32_t alignment;
    uint32_t bitDepth;
    uint32_t strideAlignment;
    uint32_t sliceAlignment;
};

struct JpegEncInputData {
    ImageBufferProperty* inputProperty;
    ImageFormat outputFormat;
    AfbcParam* afbcParam;
    JpegScaleConfig* scaleParam;
    RotationAngle rotation;
    union {
        std::vector<BufferData>* inVecBuffer;
        BufferData* inBuffer;
    };
    BufferData* outBuffer;
    uint32_t quality;
    bool inputQTableEnable;
    JpegQuantTable* quantTable;
    uint32_t restartInterval;
    bool fillThumbEnable;
    JpegThumb* thumb;
};

struct JpegEncConfig {
    ImageBufferProperty* inputProperty;
    ImageFormat outputFormat;
    AfbcParam* afbcParam;
    JpegScaleConfig* scaleParam;
    RotationAngle rotation;
    uint32_t restartInterval;
    uint32_t quality;
    bool inputQTableEnable;
    JpegQuantTable* quantTable;
};

struct JpegEncInBuffer {
    union {
        std::vector<BufferData>* inVecBuffer;
        BufferData* inBuffer;
    };
    BufferData* outBuffer;
    bool fillThumbEnable;
    JpegThumb* thumb;
};

struct JpegDecConfig {
    uint32_t origWidth;
    uint32_t origHeight;
    ImageFormat inputFormat;
    ImageFormat outputFormat;
    ColorSpace inColorSpace;
    ColorSpace outColorSpace;
    uint32_t inBufferSize;
    uint32_t planesNum;
    bool enabledDownScaled;
    uint32_t downScaleWidth;
    uint32_t downScaleHeight;
    AfbcParam* afbcParam;
};

struct JpegDecInBuffer {
    BufferData* inBuffer;
    BufferData* outBuffer;
};

struct JpegDecInputData {
    ImageFormat outputFormat;
    ColorSpace colorSpace;
    uint32_t inBufferSize;
    uint32_t planesNum;
    bool enabledDownScaled;
    uint32_t downScaleWidth;
    uint32_t downScaleHeight;
    AfbcParam* afbcParam;
    BufferData* inBuffer;
};

struct JpegOutputBuffer {
    BufferData outputData;
    uint32_t width;
    uint32_t height;
    uint32_t wStride;
    uint32_t hStride;
    ImageFormat outFormat;
    ColorSpace outColorSpace;
};

enum class CodecType {
    MIMETYPE_IMAGE_ANDROID_HEIC,
    MIMETYPE_VIDEO_HEVC,
};

enum class BitRateModeType {
    BITRATE_MODE_CQ      = 0,
    BITRATE_MODE_VBR     = 1,
    BITRATE_MODE_CBR     = 2,
    BITRATE_MODE_CBR_FD  = 3,
};

struct ColorAspects {
    uint32_t  primaries;
    uint32_t  transfer;
    uint32_t  coeffs;
    bool      fullRange;
};

struct HeifConfigParam {
    CodecType desiredMime;
    BitRateModeType bitRateMode;
    uint32_t  quality;
    int64_t   maxPTSgapToEncoder;
    uint32_t  gridWidth;
    uint32_t  gridHeight;
    uint32_t  gridRows;
    uint32_t  gridCols;
    uint32_t  iFrameInterVal;
    uint32_t  frameRate;
    uint32_t  operatingRate;
};

struct HeifEncConfig {
    ImageBufferProperty* inputBufferProperty;
    HeifConfigParam* inputParam;
    AfbcParam* afbcParam;
    ColorAspects* colorAspect;
};

struct HeifEncUpdateParam {
    uint32_t quality;
};

struct HeifEncInBuffer {
    BufferData* inBuffer;
    BufferData* outBuffer;
};

struct RelativeLoc {
    uint32_t  offsetX;
    uint32_t  offsetY;
};

struct GridInfo {
    uint32_t offset;
    uint32_t length;
};

struct ItemInfo {
    char        itemType[8];
    uint16_t    itemId;
    GridInfo    gridInfo;
    RelativeLoc sourceRelativeLoc;
};

struct HeifEncOutputBuffer {
    BufferData          outputData;
    std::vector<ItemInfo> itemInfos;
    ColorAspects        mapColorAspect;
};

enum class GridType {
    GRID_TYPE_NONE,
    GRID_TYPE_MAIN,
    GRID_TYPE_THUMBNAIL,
    GRID_TYPE_GAINMAP,
};

struct GridLoc {
    GridType type;
    int32_t index;
    int32_t offset;
    int32_t length;
};

struct HeifDecConfig {
    ImageFormat inputFormat;
    ImageFormat outputFormat;
    ColorSpace inColorSpace;
    ColorSpace outColorSpace;
    bool enabledDownScaled;
    uint32_t downScaleXRate;
    uint32_t downScaleYRate;
    bool enabledMetadata;
    std::string mime;
    uint32_t width;
    uint32_t height;
    uint32_t gridWidth;
    uint32_t gridHeight;
    uint32_t gridCols;
    uint32_t gridRows;
    std::vector<GridLoc> gridLocs;
    std::vector<uint8_t> vps;
    std::vector<uint8_t> sps;
    std::vector<uint8_t> pps;
};

struct HeifDecOutputBuffer : public JpegOutputBuffer {
    ColorAspects colorAspect;
};

using HeifDecInBuffer = JpegDecInBuffer;
using ImageStatus = JpegStatus;

}
namespace heifxring = jpegxring;
#endif
