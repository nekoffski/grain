add_library(grain STATIC
    core/Core.cpp
)

target_include_directories(grain PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(grain PUBLIC kcore::kcore)
