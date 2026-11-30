#pragma once

#include "base/Base.hh"
#include "core/domain/cv/Image.hh"
#include "core/domain/cv/ImageOperation.hh"

namespace grain {

class CpuImageOperation : public kc::NonCopyable, public kc::NonMovable {
   public:
    virtual ~CpuImageOperation() = default;

    virtual Image process(const Image& input) const = 0;
};

}  // namespace grain
