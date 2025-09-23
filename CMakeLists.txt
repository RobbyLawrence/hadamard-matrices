cmake_minimum_required(VERSION 3.15)
project(HadamardMatrices LANGUAGES CXX)

# Require C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Export compile_commands.json for clangd / Zed
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find Homebrew-installed GMP + NTL
find_path(GMP_INCLUDE_DIR gmp.h
  HINTS /opt/homebrew/opt/gmp/include /usr/local/include)
find_library(GMP_LIB gmp
  HINTS /opt/homebrew/opt/gmp/lib /usr/local/lib)

find_path(NTL_INCLUDE_DIR NTL/ZZX.h
  HINTS /opt/homebrew/opt/ntl/include /usr/local/include)
find_library(NTL_LIB ntl
  HINTS /opt/homebrew/opt/ntl/lib /usr/local/lib)

if(NOT GMP_INCLUDE_DIR OR NOT GMP_LIB)
    message(FATAL_ERROR "Could not find GMP. Try: brew install gmp")
endif()
if(NOT NTL_INCLUDE_DIR OR NOT NTL_LIB)
    message(FATAL_ERROR "Could not find NTL. Try: brew install ntl")
endif()

# Add your source files
add_executable(ntl_test src/ntl_test.cpp)

# Add include paths
target_include_directories(ntl_test PRIVATE ${GMP_INCLUDE_DIR} ${NTL_INCLUDE_DIR})

# Link libraries
target_link_libraries(ntl_test PRIVATE ${NTL_LIB} ${GMP_LIB})
