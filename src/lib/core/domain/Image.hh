#pragma once

#include <variant>

#include "base/Base.hh"

namespace grain {

enum class ImageDataFormat { raw, rgb, srgb };

struct Pixel {
    float r;
    float g;
    float b;
};

struct Raw {};

using ImageData = std::variant<Pixel, Raw>;

struct Image {
    u32 width;
    u32 height;
    ImageDataFormat format;
    ImageData data;
};

}  // namespace grain
