#pragma once

#include "backends/cpu/CpuImageOperation.hh"
#include "core/domain/cv/Kernel.hh"

namespace grain {

class CpuGaussianBlur : public CpuImageOperation {
   public:
    explicit CpuGaussianBlur(const OpGaussianBlur& op);

    Image process(const Image& input) const override;

   private:
    f32 m_sigma;
    Kernel m_gaussianKernel;
};

}  // namespace grain