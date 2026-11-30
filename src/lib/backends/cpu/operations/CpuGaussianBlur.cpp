#include "CpuGaussianBlur.hh"

namespace grain {

CpuGaussianBlur::CpuGaussianBlur(const OpGaussianBlur& op)
    : m_sigma(op.sigma), m_gaussianKernel(Kernel::gaussian(op.sigma)) {}

Image CpuGaussianBlur::process(const Image& input) const {
    return KernelHelper::convolve2D(input, m_gaussianKernel);
}

}  // namespace grain
