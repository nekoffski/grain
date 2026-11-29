add_executable(grain-cli main.cpp)
target_link_libraries(grain-cli PRIVATE grain)
set_target_properties(grain-cli PROPERTIES OUTPUT_NAME grain)
