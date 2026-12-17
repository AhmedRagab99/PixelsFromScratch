add_executable(software_rasterization src/main.cpp src/FrameBuffer.h)

target_link_libraries(software_rasterization PRIVATE
    glm::glm
    SDL3::SDL3
)
