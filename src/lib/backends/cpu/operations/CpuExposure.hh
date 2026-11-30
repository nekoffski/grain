#pragma once

#include "backends/cpu/CpuImageOperation.hh"
#include "core/domain/ImageOperation.hh"

namespace grain {

class CpuExposure : public CpuImageOperation {
   public:
    explicit CpuExposure(const OpExposure& op);

    Image process(const Image& input) const override;

   private:
    f32 m_ev;
};

}  // namespace grain
