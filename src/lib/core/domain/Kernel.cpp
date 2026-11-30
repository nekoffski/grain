#include "Kernel.hh"

namespace grain {

Kernel Kernel::gaussian(u32 width, u32 height, f32 sigma) {
    // if (width == 0 || height == 0 || width % 2 == 0 || height % 2 == 0) {
    //     throw std::invalid_argument(
    //         "Gaussian kernel dimensions must be positive and odd"
    //     );
    // }

    // if (!std::isfinite(sigma) || sigma <= 0.0f) {
    //     throw std::invalid_argument("Sigma must be positive and finite");
    // }

    Kernel kernel(width, height);
    kernel.weights.resize(width * height);

    const f32 cx = static_cast<f32>(width / 2);
    const f32 cy = static_cast<f32>(height / 2);
    const f32 sigma2 = sigma * sigma;

    f64 sum = 0.0;

    for (u32 y = 0; y < height; ++y) {
        for (u32 x = 0; x < width; ++x) {
            const f32 dx = static_cast<f32>(x) - cx;
            const f32 dy = static_cast<f32>(y) - cy;

            const f32 weight = std::exp(-(dx * dx + dy * dy) / (2.0f * sigma2));

            kernel.weights[y * width + x] = weight;
            sum += weight;
        }
    }

    for (auto& weight : kernel.weights) {
        weight = static_cast<f32>(weight / sum);
    }

    return kernel;
}

Kernel Kernel::gaussian(f32 sigma) {
    const u32 radius = std::ceil(3.0f * sigma);
    const u32 size = 2 * radius + 1;
    return gaussian(size, size, sigma);
}

Pixels KernelHelper::convolve2D(PixelView pixels, const Kernel& kernel) {
    Pixels output(pixels.data.size());

    const int kw = kernel.width;
    const int kh = kernel.height;

    const int radiusX = kw / 2;
    const int radiusY = kh / 2;

    for (int y = 0; y < pixels.height; ++y) {
        for (int x = 0; x < pixels.width; ++x) {
            Pixel sum{0, 0, 0};

            for (int ky = 0; ky < kh; ++ky) {
                for (int kx = 0; kx < kw; ++kx) {
                    const int sx = std::clamp(
                        x + kx - radiusX, 0, static_cast<int>(pixels.width) - 1
                    );

                    const int sy = std::clamp(
                        y + ky - radiusY, 0, static_cast<int>(pixels.height) - 1
                    );

                    const auto& p = pixels.data[sy * pixels.width + sx];
                    const float weight = kernel.weights[ky * kw + kx];

                    sum.r += p.r * weight;
                    sum.g += p.g * weight;
                    sum.b += p.b * weight;
                }
            }
            output[y * pixels.width + x] = sum;
        }
    }

    return output;
}

}  // namespace grain
