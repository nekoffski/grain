#include "CpuPipeline.hh"

#include <kcore/Functional.hh>
#include <kcore/Profiler.hh>

#include "operations/CpuExposure.hh"
#include "operations/CpuGaussianBlur.hh"
#include "operations/CpuToneMap.hh"

namespace grain {

CpuPipeline::CpuPipeline(const Settings& settings) : m_settings(settings) {}

Image CpuPipeline::process(const Image& input) {
    KCORE_PROFILE_FUNCTION();

    auto output = input;

    for (auto& operation : m_operations) {
        output = operation->process(output);
    }

    return output;
}

Result<void> CpuPipeline::validate() { return Result<void>(); }

void CpuPipeline::addOperation(const ImageOperation& operation) {
    std::visit(
        kc::Overloader{
            [&](const OpExposure& op) { addOperation<CpuExposure>(op); },
            [&](const OpGaussianBlur& op) {
                addOperation<CpuGaussianBlur>(op);
            },
            [&](const OpToneMap& op) { addOperation<CpuToneMap>(op); }
        },
        operation
    );
}

}  // namespace grain
