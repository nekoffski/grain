#pragma once

#include "Image.hh"
#include "ImageOperation.hh"
#include "base/Base.hh"

namespace grain {

enum class PipelineBacked {
    cpu,
};

class Pipeline : public kc::NonCopyable, public kc::NonMovable {
   public:
    virtual ~Pipeline() = default;

    template <typename... Operations>
        requires(std::constructible_from<ImageOperation, Operations> && ...)
    void addOperations(const Operations&... operations) {
        (addOperation(operations), ...);
    }

    virtual Image process(const Image& input) = 0;
    virtual Result<void> validate() = 0;

    virtual PipelineBacked backend() const = 0;

    virtual void addOperation(const ImageOperation& operation) = 0;
};

}  // namespace grain
