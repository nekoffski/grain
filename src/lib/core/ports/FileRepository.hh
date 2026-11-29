#pragma once

#include <vector>

#include "base/Base.hh"
#include "core/domain/Storage.hh"

namespace grain {

class FileRepository : public kc::NonCopyable, public kc::NonMovable {
   public:
    virtual ~FileRepository() = default;

    virtual std::vector<FileEntry> list(const std::string& address) const = 0;
};

}  // namespace grain
