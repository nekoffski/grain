#pragma once

#include <variant>

#include "Image.hh"
#include "base/Base.hh"

namespace grain {

template <ImageEncoding Encoding>
struct OperationBase {
    static constexpr ImageEncoding requiredEncoding() { return Encoding; }
};

struct OpExposure : OperationBase<ImageEncoding::rgb> {
    f32 ev;
};

struct OpGaussianBlur : OperationBase<ImageEncoding::rgb> {
    f32 sigma;
};

using ImageOperation = std::variant<OpExposure, OpGaussianBlur>;

}  // namespace grain
