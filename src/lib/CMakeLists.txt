add_library(grain STATIC
    # -- base
    "base/Error.cpp"
    # -- domain
    "domain/Storage.cpp"
    # -- adapters
    "adapters/disk/DiskFileRepository.cpp"
)

target_include_directories(grain PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(grain PUBLIC kcore::kcore)
