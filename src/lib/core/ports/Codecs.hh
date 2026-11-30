#pragma once

#include <span>

#include "base/Base.hh"
#include "core/domain/cv/Image.hh"

namespace grain {

class RawDecoder : public kc::NonCopyable, public kc::NonMovable {
   public:
    virtual ~RawDecoder() = default;

    virtual Result<Image> decode(std::span<const Byte> bytes) = 0;
};

enum class OutputFormat {
    jpeg,
};

class ImageEncoder : public kc::NonCopyable, public kc::NonMovable {
   public:
    virtual ~ImageEncoder() = default;

    virtual Result<std::vector<Byte>> encode(
        const Image& image, OutputFormat format
    ) = 0;
};

}  // namespace grain
