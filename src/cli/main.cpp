#include "adapters/disk/DiskFileRepository.hh"
#include "backends/cpu/CpuPipeline.hh"
#include "base/Base.hh"

using namespace grain;

int main() {
    log::init();

    kc::FileSystem fs;
    DiskFileRepository repo{fs};

    log::info("Hello world");

    CpuPipeline::Settings settings;
    CpuPipeline pipeline{settings};

    return 0;
}
