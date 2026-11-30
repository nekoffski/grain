add_library(grain STATIC
    # -- base
    "base/Error.cpp"
    # -- domain
    "core/domain/Storage.cpp"
    "core/domain/Pipeline.cpp"
    "core/domain/Kernel.cpp"
    # -- adapters
    "adapters/storage/DiskFileRepository.cpp"
    "adapters/codecs/LibRawDecoder.cpp"
    "adapters/codecs/TurboJpegEncoder.cpp"
    # -- backends
    "backends/cpu/CpuPipeline.cpp"
    "backends/cpu/operations/CpuExposure.cpp"
    "backends/cpu/operations/CpuGaussianBlur.cpp"
)

find_package(libraw)
find_package(libjpeg-turbo)

target_include_directories(grain PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(grain PUBLIC kcore::kcore libraw::libraw libjpeg-turbo::libjpeg-turbo)
