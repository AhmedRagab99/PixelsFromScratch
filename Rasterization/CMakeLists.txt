# add_executable(software_rasterization src/main.cpp src/Application.h src/FrameBuffer.h)
project(Rasterization)
file(GLOB SOURCES CONFIGURE_DEPENDS
    "src/*.cpp"
    "src/*.h"
)
add_executable(${PROJECT_NAME} ${SOURCES})

target_compile_definitions(${PROJECT_NAME} PRIVATE
    OBJ_DIR="${CMAKE_SOURCE_DIR}/obj")

target_link_libraries(${PROJECT_NAME} PRIVATE
    glm::glm
    SDL3::SDL3
)
