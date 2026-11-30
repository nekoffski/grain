#pragma once

#include <variant>

#include "base/Base.hh"

namespace grain {

enum class ImageDataFormat { raw, rgb, srgb };

struct Pixel {
    f32 r;
    f32 g;
    f32 b;
};

using Pixels = std::vector<Pixel>;

struct PixelView {
    std::span<const Pixel> data;
    u32 width;
    u32 height;
};

struct Raw {};

using ImageData = std::variant<Pixels, Raw>;

struct Image {
    u32 width;
    u32 height;
    ImageDataFormat format;
    ImageData data;
};

class ImageDecoder : public kc::NonCopyable, public kc::NonMovable {
   public:
    virtual ~ImageDecoder() = default;
};

}  // namespace grain
