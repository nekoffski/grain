#pragma once

#include <memory>
#include <vector>

#include "CpuImageOperation.hh"
#include "core/domain/cv/Pipeline.hh"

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
    template <typename Operation, typename... Args>
        requires std::derived_from<Operation, CpuImageOperation> &&
                 std::is_constructible_v<Operation, Args...>
    void addOperation(Args&&... args) {
        m_operations.push_back(
            std::make_unique<Operation>(std::forward<Args>(args)...)
        );
    }

    Settings m_settings;
    std::vector<std::unique_ptr<CpuImageOperation>> m_operations;
};

}  // namespace grain
