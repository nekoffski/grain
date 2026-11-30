#pragma once

#include "Image.hh"
#include "base/Base.hh"

namespace grain {

struct Kernel {
    static Kernel gaussian(u32 width, u32 height, f32 sigma);
    static Kernel gaussian(f32 sigma);

    u32 width;
    u32 height;
    std::vector<f32> weights;
};

class KernelHelper : public kc::StaticClass {
   public:
    static Pixels convolve2D(PixelView pixels, const Kernel& kernel);
};

}  // namespace grain
