#pragma once

#include "core/ports/Codecs.hh"

namespace grain {

class TurboJpegEncoder : public ImageEncoder {
   public:
    Result<std::vector<Byte>> encode(
        const Image& image, OutputFormat format
    ) override;
};

}  // namespace grain
