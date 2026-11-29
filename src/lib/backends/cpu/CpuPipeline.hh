#pragma once

#include "core/domain/Pipeline.hh"

namespace grain {

class CpuPipeline : public Pipeline {
   public:
    struct Settings {};

    explicit CpuPipeline(const Settings& settings);

    Image process(const Image& input) override;
    Result<void> validate() override;

    PipelineBacked backend() const override { return PipelineBacked::cpu; }

    void addOperation(const ImageOperation& operation) override;

   private:
    Settings m_settings;
};

}  // namespace grain
