#pragma once

#include <kcore/io/FileSystem.hh>

#include "core/ports/FileRepository.hh"

namespace grain {

class DiskFileRepository : public FileRepository {
   public:
    explicit DiskFileRepository(const kc::FileSystem& fs);

    std::vector<FileEntry> list(const std::string& address) const override;
    Result<std::vector<Byte>> read(const Location& location) const override;
    Result<void> write(
        const Location& address, std::span<const Byte> data
    ) const override;

   private:
    const kc::FileSystem& m_fs;
};

}  // namespace grain