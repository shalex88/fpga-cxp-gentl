cmake_minimum_required(VERSION 3.20)

# Simple discovery example
add_executable(simple_discovery simple_discovery.cpp)
target_link_libraries(simple_discovery PRIVATE FpgaCXPProducer)
target_include_directories(simple_discovery PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Loader example (using GenTLLoader for dynamic loading)
add_executable(loader_example loader_example.cpp ${CMAKE_SOURCE_DIR}/src/GenTLLoader.cpp)
target_include_directories(loader_example PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(loader_example PRIVATE ${CMAKE_DL_LIBS})
