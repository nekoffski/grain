#include "DiskFileRepository.hh"

#include <kcore/String.hh>

#include "base/Base.hh"

namespace grain {

DiskFileRepository::DiskFileRepository(const kc::FileSystem& fs) : m_fs(fs) {}

std::vector<FileEntry> DiskFileRepository::list(
    const std::string& address
) const {
    auto list = m_fs.listFiles(Path{address});

    if (not list) {
        return {};
    }

    std::vector<FileEntry> result;
    result.reserve(list->size());

    for (const auto& path : *list) {
        auto absolute = path.absolute();

        if (not absolute) {
            log::warn("Could not parse absolute path: {}", path.str());
            continue;
        }

        Location location{.path = absolute->str(), .type = LocationType::local};

        auto filenameWithExt = path.filenameWithExtension();
        auto chunks = kc::split(filenameWithExt, ".");

        if (filenameWithExt.size() <= 1) {
            chunks.push_back("");
        }

        result.push_back(
            FileEntry{
                .name = chunks[0],
                .extension = chunks[1],  // todo: handle complex extensions
                .location = std::move(location)
            }
        );
    }
    return result;
}

}  // namespace grain
