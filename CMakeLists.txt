cmake_minimum_required(VERSION 3.10)
project(HybridInventoryManager)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

include_directories(include)

# Compile the C file as C
set_source_files_properties(src/inventory.c PROPERTIES LANGUAGE C)

add_executable(inventory_manager
    src/inventory.c
    src/InventoryManager.cpp
    src/main.cpp
)

target_compile_options(inventory_manager PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-Wall -Wextra>
    $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>
)
