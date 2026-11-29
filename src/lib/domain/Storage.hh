#pragma once

#include "base/Base.hh"

namespace grain {

enum class LocationType { local, remote, s3 };
static std::string locationTypeToString(LocationType type);

struct Location {
    std::string str() const;

    std::string path;
    LocationType type;
};

struct FileEntry {
    std::string str() const;

    std::string name;
    std::string extension;
    Location location;
};

}  // namespace grain
