#include "CpuToneMap.hh"

namespace grain {

CpuToneMap::CpuToneMap(const OpToneMap& op)
    : m_highlightKnee(op.highlightKnee) {}

Image CpuToneMap::process(const Image& image) const {
    auto output = image;
    auto& knee = m_highlightKnee;

    for (auto& [r, g, b] : output.data) {
        if (const auto y = 0.2126 * r + 0.7152 * g + 0.0722 * b; y > knee) {
            const f32 excess = y - knee;
            const f32 headroom = 1.0f - knee;
            const f32 my = knee + headroom * excess / (excess + headroom);
            const f32 factor = my / y;

            r *= factor;
            g *= factor;
            b *= factor;
        }
    }

    return output;
}

}  // namespace grain
