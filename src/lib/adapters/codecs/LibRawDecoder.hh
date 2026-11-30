#pragma once

#include "core/ports/Codecs.hh"

namespace grain {

class LibRawDecoder : public RawDecoder {
   public:
    Result<Image> decode(std::span<const Byte> bytes) override;
};

}  // namespace grain
