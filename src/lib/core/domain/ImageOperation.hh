#pragma once

#include <variant>

#include "Image.hh"
#include "base/Base.hh"

namespace grain {

template <ImageDataFormat Format>
struct OperationBase {
    static constexpr ImageDataFormat requiredFormat() { return Format; }
};

struct OpExposure : OperationBase<ImageDataFormat::rgb> {
    f32 ev;
};

struct OpGaussianBlur : OperationBase<ImageDataFormat::rgb> {
    f32 radius;
};

using ImageOperation = std::variant<OpExposure, OpGaussianBlur>;

}  // namespace grain
