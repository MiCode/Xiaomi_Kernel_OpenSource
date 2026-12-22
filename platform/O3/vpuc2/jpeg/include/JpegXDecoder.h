/* Copyright (C) 2022-2023 XiaoMi, Inc. */

#ifndef JPEGXDECODER_H
#define JPEGXDECODER_H
#include <JpegUtils.h>
#include <memory>

namespace jpegxring {

JpegStatus DecodeJpeg(JpegDecInputData& inData, JpegOutputBuffer& outData);

class JpegXDecoder {
public:
    JpegXDecoder(bool enableThread = false);
    ~JpegXDecoder();
    JpegStatus init(JpegDecConfig& config);
    JpegStatus decode(JpegDecInBuffer& inBuf, JpegOutputBuffer& outBuf);
    JpegStatus destroy();

private:
    JpegXDecoder& operator=(const JpegXDecoder&) = delete;
    JpegXDecoder(const JpegXDecoder&) = delete;
    class Impl;
    std::shared_ptr<Impl> mImpl;
};
}
#endif
