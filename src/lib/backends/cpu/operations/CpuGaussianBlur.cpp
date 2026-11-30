#include "CpuGaussianBlur.hh"

namespace grain {

CpuGaussianBlur::CpuGaussianBlur(const OpGaussianBlur& op)
    : m_sigma(op.sigma), m_gaussianKernel(Kernel::gaussian(op.sigma)) {}

Image CpuGaussianBlur::process(const Image& input) const {
    PixelView pixels{
        .data = std::get<Pixels>(input.data),
        .width = input.width,
        .height = input.height
    };

    return Image{
        .width = input.width,
        .height = input.height,
        .format = input.format,
        .data = KernelHelper::convolve2D(pixels, m_gaussianKernel)
    };
}

}  // namespace grain
