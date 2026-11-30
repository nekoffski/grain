
#include <kcore/Profiler.hh>

#include "adapters/codecs/LibRawDecoder.hh"
#include "adapters/codecs/TurboJpegEncoder.hh"
#include "adapters/storage/DiskFileRepository.hh"
#include "backends/cpu/CpuPipeline.hh"
#include "backends/cpu/operations/CpuExposure.hh"
#include "base/Base.hh"

using namespace grain;

int main() {
    log::init();
    KCORE_PROFILE_REGISTER_THREAD();

    kc::FileSystem fs;
    DiskFileRepository repo{fs};
    LibRawDecoder decoder;

    std::string path{"/Users/kaper/Photos/olymp/P9250002.ORF"};
    auto bytes = unwrap(repo.read({.path = path, .type = LocationType::local}));
    auto image = unwrap(decoder.decode(bytes));

    log::info("Hello world");

    CpuPipeline::Settings settings;
    CpuPipeline pipeline{settings};

    pipeline.addOperation(OpExposure{.ev = 2.7f});
    pipeline.addOperation(OpGaussianBlur{.sigma = 2.0f});

    auto outputImage = pipeline.process(image);

    TurboJpegEncoder encoder;
    auto jpegBytes = unwrap(encoder.encode(outputImage, OutputFormat::jpeg));

    log::expect(repo.write(
        {.path = "./output.jpg", .type = LocationType::local}, jpegBytes
    ));

    KCORE_PROFILE_DUMP_SUMMARY();
    return 0;
}
