#include "CpuGaussianBlur.hh"

namespace grain {

CpuGaussianBlur::CpuGaussianBlur(const OpGaussianBlur& op)
    : m_sigma(op.sigma), m_gaussianKernel(Kernel::gaussian(op.sigma)) {}

Image CpuGaussianBlur::process(const Image& input) const {
    PixelView pixels{
        .data = input.data, .width = input.width, .height = input.height
    };

    return Image{
        .width = input.width,
        .height = input.height,
        .encoding = input.encoding,
        .data = KernelHelper::convolve2D(pixels, m_gaussianKernel)
    };
}

}  // namespace grain
