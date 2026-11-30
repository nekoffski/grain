#pragma once

#include <variant>

#include "base/Base.hh"

namespace grain {

enum class ImageEncoding { rgb, srgb };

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

struct Image {
    u32 width;
    u32 height;
    ImageEncoding encoding;
    Pixels data;
};

class ImageDecoder : public kc::NonCopyable, public kc::NonMovable {
   public:
    virtual ~ImageDecoder() = default;
};

}  // namespace grain
