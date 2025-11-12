cmake_minimum_required(VERSION 3.20)

# GenTL Producer sources
set(GENTL_SOURCES
    GenTL.cpp
    SystemModule.cpp
    DeviceModule.cpp
    StreamModule.cpp
    FpgaTransport.cpp
)

# Create GenTL Producer library (.cti)
add_library(FpgaCXPProducer SHARED ${GENTL_SOURCES})

target_include_directories(FpgaCXPProducer
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/include
)

# Set output name to .cti extension (GenTL standard)
set_target_properties(FpgaCXPProducer PROPERTIES
    OUTPUT_NAME "libFpgaCXP"
    SUFFIX ".cti"
    PREFIX ""
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    POSITION_INDEPENDENT_CODE ON
)

# Note: Add GenICam and logging dependencies as needed
# target_link_libraries(FpgaCXPProducer PRIVATE GenICam::GenApi spdlog::spdlog)
