cmake_minimum_required(VERSION 3.15)
project(leaf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable warnings
if(MSVC)
  add_compile_options(/W4 /WX)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Werror=return-type)
endif()

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Fetch FTXUI
include(FetchContent)
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
  GIT_TAG        v6.1.9
)
FetchContent_MakeAvailable(ftxui)

# Main Executable
add_executable(leaf src/main.cpp)

# Link directories
target_include_directories(leaf PRIVATE src)

# Link FTXUI
target_link_libraries(leaf
  PRIVATE
    ftxui::component
    ftxui::dom
    ftxui::screen
)
