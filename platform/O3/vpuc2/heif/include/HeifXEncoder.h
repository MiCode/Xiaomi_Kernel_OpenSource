#ifndef HEIFXENCODER_H
#define HEIFXENCODER_H
#include <memory>
#include <JpegUtils.h>

namespace jpegxring {

class HeifXEncoder {
public:
HeifXEncoder();
~HeifXEncoder();
ImageStatus init(HeifEncConfig& config);
ImageStatus encode(HeifEncInBuffer& inBuf, HeifEncOutputBuffer& outBuf);
ImageStatus updateParam(HeifEncUpdateParam& param);
ImageStatus destroy();

private:
HeifXEncoder& operator=(const HeifXEncoder &) = delete;
HeifXEncoder(const HeifXEncoder &) = delete;
class Impl;
std::shared_ptr<Impl> mImpl;
};
}
#endif
