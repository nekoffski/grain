#include "CpuPipeline.hh"

namespace grain {

CpuPipeline::CpuPipeline(const Settings& settings) : m_settings(settings) {}

Image CpuPipeline::process(const Image& input) { return Image(); }

Result<void> CpuPipeline::validate() { return Result<void>(); }

void CpuPipeline::addOperation(const ImageOperation& operation) {}

}  // namespace grain