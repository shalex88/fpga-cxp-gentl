cmake_minimum_required(VERSION 3.20)
project(FpgaCXPGenTL VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build options
option(BUILD_EXAMPLES "Build example applications" ON)

# GenTL Producer Library
add_subdirectory(src)

# Examples (optional)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Install rules
install(FILES src/GenTL.h
        DESTINATION include)

install(TARGETS FpgaCXPProducer
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib)
