#include "LibRawDecoder.hh"

#include <libraw/libraw.h>

#include <kcore/Profiler.hh>

namespace grain {

namespace {

Result<Image> toError(int status) {
    return Error::unexpected(
        kc::ErrorCode::invalidArgument, "Failed to decode image: {}",
        libraw_strerror(status)
    );
}

Result<Image> extractImage(LibRaw& raw) {
    KCORE_PROFILE_FUNCTION();

    int error = LIBRAW_SUCCESS;
    using RawImage = libraw_processed_image_t;

    std::unique_ptr<RawImage, decltype(&LibRaw::dcraw_clear_mem)> result(
        raw.dcraw_make_mem_image(&error), &LibRaw::dcraw_clear_mem
    );

    if (not result || error != LIBRAW_SUCCESS) {
        return toError(error);
    }

    if (result->type != LIBRAW_IMAGE_BITMAP || result->colors != 3 ||
        result->bits != 16) {
        return Error::unexpected(
            kc::ErrorCode::invalidArgument,
            "Unexpected image format: type={}, colors={}, bits={}",
            fmt::underlying(result->type), result->colors, result->bits
        );
    }

    const size_t pixelCount =
        static_cast<size_t>(result->width) * result->height;

    if (result->data_size != pixelCount * 3 * sizeof(u16)) {
        return Error::unexpected(
            kc::ErrorCode::invalidArgument, "Unexpected RGB buffer size"
        );
    }

    const auto* rgb = reinterpret_cast<const uint16_t*>(result->data);

    Pixels pixels(pixelCount);

    for (u64 i = 0; i < pixelCount; ++i) {
        pixels[i] = Pixel{
            .r = rgb[i * 3 + 0] / 65535.0f,
            .g = rgb[i * 3 + 1] / 65535.0f,
            .b = rgb[i * 3 + 2] / 65535.0f
        };
    }

    return Image{
        .width = result->width,
        .height = result->height,
        .encoding = ImageEncoding::rgb,
        .data = std::move(pixels),
    };
}

}  // namespace

Result<Image> LibRawDecoder::decode(std::span<const Byte> bytes) {
    KCORE_PROFILE_FUNCTION();
    LibRaw raw;

    auto& p = raw.imgdata.params;

    p.use_camera_wb = 1;
    p.output_color = 1;
    p.output_bps = 16;
    p.no_auto_bright = 1;
    p.gamm[0] = 1.0;
    p.gamm[1] = 1.0;

    {
        KCORE_PROFILE_REGION("open_buffer");
        if (auto s = raw.open_buffer(bytes.data(), bytes.size());
            s != LIBRAW_SUCCESS) {
            return toError(s);
        }
    }

    {
        KCORE_PROFILE_REGION("unpack");
        if (auto s = raw.unpack(); s != LIBRAW_SUCCESS) {
            return toError(s);
        }
    }

    {
        KCORE_PROFILE_REGION("dcraw_process");
        if (auto s = raw.dcraw_process(); s != LIBRAW_SUCCESS) {
            return toError(s);
        }
    }

    return extractImage(raw);
}

}  // namespace grain
