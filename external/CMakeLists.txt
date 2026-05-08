file(GLOB_RECURSE SOURCES ${PROJECT_SOURCE_DIR}/external/src/*.cpp ${PROJECT_SOURCE_DIR}/external/src/*.inl ${PROJECT_SOURCE_DIR}/external/src/*.c)
message("External sources : ${SOURCES}")

# Get GLFW 3.4 from GitHub
include(FetchContent)

FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw
        GIT_TAG 3.4
)

FetchContent_GetProperties(glfw)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
        entt
        GIT_REPOSITORY https://github.com/skypjack/entt
        GIT_TAG v3.2.0
)

FetchContent_MakeAvailable(entt)

include_directories(${PROJECT_SOURCE_DIR}/external/include)
include_directories(${PROJECT_SOURCE_DIR}/external/include/backends)

add_library(External ${SOURCES})

target_include_directories(External PUBLIC ${PROJECT_SOURCE_DIR}/external/include)

target_link_libraries(External PUBLIC glfw EnTT)
