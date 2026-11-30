#include "TurboJpegEncoder.hh"

#include <turbojpeg.h>

#include <kcore/Profiler.hh>

namespace grain {

namespace {

f32 linearToSrgb(float x) {
    if (x <= 0.0031308f) {
        return 12.92f * x;
    }

    return 1.055f * std::pow(x, 1.0f / 2.4f) - 0.055f;
}

u8 toByte(f32 linear) {
    const f32 x = std::clamp(linear, 0.0f, 1.0f);
    const f32 encoded = linearToSrgb(x);
    return static_cast<u8>(std::lround(encoded * 255.0f));
}

}  // namespace

Result<std::vector<Byte>> TurboJpegEncoder::encode(
    const Image& image, OutputFormat format
) {
    KCORE_PROFILE_FUNCTION();

    if (format != OutputFormat::jpeg) {
        return Error::unexpected(
            kc::ErrorCode::invalidArgument, "Expected JPEG output format"
        );
    }

    auto pixels = std::get_if<Pixels>(&image.data);

    if (not pixels) {
        return Error::unexpected(
            kc::ErrorCode::invalidArgument, "Expected valid image pixels"
        );
    }

    if (image.width == 0 || image.height == 0 || image.width > INT_MAX ||
        image.height > INT_MAX ||
        pixels->size() != static_cast<u64>(image.width) * image.height) {
        return Error::unexpected(
            kc::ErrorCode::invalidArgument,
            "Invalid image dimensions or pixel data"
        );
    }

    std::vector<Byte> rgb(pixels->size() * 3);

    for (u64 i = 0; i < pixels->size(); ++i) {
        const auto& pixel = (*pixels)[i];

        rgb[i * 3 + 0] = toByte(pixel.r);
        rgb[i * 3 + 1] = toByte(pixel.g);
        rgb[i * 3 + 2] = toByte(pixel.b);
    }

    std::unique_ptr<void, decltype(&tj3Destroy)> encoder(
        tj3Init(TJINIT_COMPRESS), &tj3Destroy
    );

    if (not encoder) {
        return Error::unexpected(
            ErrorCode::internalError, "Failed to initialize JPEG encoder"
        );
    }

    constexpr int quality = 90;

    if (tj3Set(encoder.get(), TJPARAM_QUALITY, quality) < 0 ||
        tj3Set(encoder.get(), TJPARAM_SUBSAMP, TJSAMP_444) < 0) {
        return Error::unexpected(
            ErrorCode::internalError, "Failed to set JPEG encoder parameters"
        );
    }

    unsigned char* output = nullptr;
    size_t outputSize = 0;

    const int status = tj3Compress8(
        encoder.get(), rgb.data(), static_cast<int>(image.width),
        0,  // Packed RGB, default row stride
        static_cast<int>(image.height), TJPF_RGB, &output, &outputSize
    );

    std::unique_ptr<unsigned char, decltype(&tj3Free)> jpeg(output, &tj3Free);

    if (status < 0) {
        return Error::unexpected(
            ErrorCode::internalError, "Failed to compress JPEG"
        );
    }

    std::vector<Byte> bytes(outputSize);
    std::memcpy(bytes.data(), jpeg.get(), outputSize);
    return bytes;
}

}  // namespace grain
