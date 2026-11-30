#include "CpuExposure.hh"

namespace grain {

CpuExposure::CpuExposure(const OpExposure& op) : m_ev(op.ev) {}

Image CpuExposure::process(const Image& input) const {
    auto output = input;
    auto& data = std::get<Pixels>(output.data);

    f32 scale = std::pow(2.0f, m_ev);

    for (auto& pixel : data) {
        pixel.r *= scale;
        pixel.g *= scale;
        pixel.b *= scale;
    }

    return output;
}

}  // namespace grain
