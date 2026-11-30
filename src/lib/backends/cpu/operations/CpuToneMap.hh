#pragma once

#include "backends/cpu/CpuImageOperation.hh"

namespace grain {

class CpuToneMap : public CpuImageOperation {
   public:
    explicit CpuToneMap(const OpToneMap& op);

    Image process(const Image& image) const override;

   private:
    f32 m_highlightKnee;
};

}  // namespace grain
