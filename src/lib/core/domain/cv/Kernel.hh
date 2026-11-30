#pragma once

#include "Image.hh"
#include "base/Base.hh"
#include "core/domain/math/Types.hh"

namespace grain {

struct Kernel {
    static Kernel gaussian(const Size2<u32>& shape, f32 sigma);
    static Kernel gaussian(f32 sigma);

    u32 width;
    u32 height;
    std::vector<f32> weights;
};

class KernelHelper : public kc::StaticClass {
   public:
    static Image convolve2D(const Image& image, const Kernel& kernel);
};

}  // namespace grain
