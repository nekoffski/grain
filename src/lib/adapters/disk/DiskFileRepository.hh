#pragma once

#include <kcore/io/FileSystem.hh>

#include "core/storage/FileRepository.hh"

namespace grain {

class DiskFileRepository : public FileRepository {
   public:
    explicit DiskFileRepository(const kc::FileSystem& fs);

    std::vector<FileEntry> list(const std::string& address) const override;

   private:
    const kc::FileSystem& m_fs;
};

}  // namespace grain