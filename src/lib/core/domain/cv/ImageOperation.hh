#pragma once

#include <variant>

#include "Image.hh"
#include "LUT.hh"
#include "base/Base.hh"

namespace grain {

struct OpExposure {
    f32 ev;
};

struct OpGaussianBlur {
    f32 sigma;
};

struct OpToneMap {
    f32 highlightKnee;
};

struct OpLUT {
    const LUT& lut;
};

using ImageOperation = std::variant<OpExposure, OpGaussianBlur, OpToneMap>;

}  // namespace grain
