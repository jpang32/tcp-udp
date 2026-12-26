cmake_minimum_required(VERSION 3.17)
project(gpu_tui CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Download FTXUI at configure time and build it with this project.
include(FetchContent)
FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
  GIT_TAG v6.1.9
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(ftxui)

find_package(Threads REQUIRED)

add_executable(gpu-tui main.cpp child.cpp)
target_compile_options(gpu-tui PRIVATE -Wall -Wextra)
target_link_libraries(gpu-tui PRIVATE
  ftxui::component ftxui::dom ftxui::screen Threads::Threads)
