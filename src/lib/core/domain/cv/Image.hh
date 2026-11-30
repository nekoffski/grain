#pragma once

#include <variant>

#include "base/Base.hh"
#include "core/domain/math/Types.hh"

namespace grain {

struct Pixel {
    f32 r;
    f32 g;
    f32 b;
};

using Pixels = std::vector<Pixel>;

struct Image {
    Size2<u32> shape;
    Pixels data;
};

class ImageDecoder : public kc::NonCopyable, public kc::NonMovable {
   public:
    virtual ~ImageDecoder() = default;
};

}  // namespace grain
