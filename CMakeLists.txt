cmake_minimum_required(VERSION 3.20)

project(MyApp
  VERSION 0.1.0
  DESCRIPTION "Short project summary"
  LANGUAGES CXX
)

# Enforce C++20 and avoid non-standard compiler extensions
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for IDEs and clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(app src/main.cpp)

# Scope headers and libraries to this target
target_include_directories(app PRIVATE include)
target_compile_features(app PRIVATE cxx_std_20)