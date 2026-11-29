#include "Storage.hh"

namespace grain {

std::string locationTypeToString(LocationType type) {
    switch (type) {
        case LocationType::local:
            return "local";
        case LocationType::remote:
            return "remote";
        case LocationType::s3:
            return "s3";
    }
    std::unreachable();
}

std::string Location::str() const {
    return fmt::format("type={}, path='{}'", locationTypeToString(type), path);
}

std::string FileEntry::str() const {
    return fmt::format(
        "name={}, extension={}, location.type={}, location.path='{}'", name,
        extension, locationTypeToString(location.type), location.path
    );
}

}  // namespace grain
