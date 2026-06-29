cmake_minimum_required(VERSION 3.16)

project(RubiksCubeSolver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    cpp_httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.18.7
)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(cpp_httplib nlohmann_json)

add_executable(backend
    server.cpp
    solver.cpp
    cube.cpp
    ida.cpp
    corner_db.cpp
    edge_db.cpp
    DBUtils.cpp
)

target_link_libraries(backend PRIVATE
    httplib
    nlohmann_json::nlohmann_json
)