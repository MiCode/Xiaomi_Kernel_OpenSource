/* Copyright (C) 2022-2023 XiaoMi, Inc. */

#ifndef JPEGXEncoder_h
#define JPEGXEncoder_h
#include <memory>
#include <JpegUtils.h>

namespace jpegxring {

JpegStatus EncodeJpeg(JpegEncInputData& inData, JpegOutputBuffer& outData);

class JpegXEncoder {
public:
JpegXEncoder(bool enableThread = false);
~JpegXEncoder();
JpegStatus init(JpegEncConfig& config);
JpegStatus encode(JpegEncInBuffer& inBuf, JpegOutputBuffer& outBuf);
JpegStatus destroy();

private:
JpegXEncoder& operator=(const JpegXEncoder &) = delete;
JpegXEncoder(const JpegXEncoder &) = delete;
class Impl;
std::shared_ptr<Impl> mImpl;
};
}
#endif
