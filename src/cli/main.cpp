#include "adapters/disk/DiskFileRepository.hh"
#include "base/Base.hh"

using namespace grain;

int main() {
    log::init();

    kc::FileSystem fs;
    DiskFileRepository repo{fs};

    log::info("Hello world");

    for (const auto& item : repo.list("./")) {
        log::info("Found file: {}", item.str());
    }

    return 0;
}
