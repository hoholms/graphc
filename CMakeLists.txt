cmake_minimum_required(VERSION 3.10)
project(graphc C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Enable warnings
if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -pedantic)
endif ()

# Source files
set(SOURCES
        src/main.c
        src/algorithms/impl/graph.c
        src/algorithms/impl/traversal.c
        src/algorithms/impl/bron_kerbosch.c
        src/algorithms/impl/prim.c
        src/algorithms/impl/dsatur.c
        src/algorithms/impl/dijkstra.c
)

# Header files
set(HEADERS
        src/algorithms/graph.h
        src/algorithms/traversal.h
        src/algorithms/bron_kerbosch.h
        src/algorithms/prim.h
        src/algorithms/dsatur.h
        src/algorithms/dijkstra.h
)

# Create executable
add_executable(graphc ${SOURCES} ${HEADERS})

# Include source directory for headers
target_include_directories(graphc PRIVATE src)

# Install target
install(TARGETS graphc DESTINATION bin)
