
cmake_minimum_required(VERSION 3.16)

project(VecQL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Field Library
add_library(vecql_field
    src/Storage/Page/Field/Field.cpp
    src/Storage/Page/Field/FieldConstruction.cpp
    src/Storage/Page/Field/FieldComprasion.cpp
    src/Storage/Page/Field/FieldSerializeAndDeserialize.cpp
)

target_include_directories(vecql_field PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
)

target_compile_options(vecql_field PRIVATE
    -Wall -Wextra -Wpedantic
)

# Tuple Library
add_library(vecql_tuple
    src/Storage/Page/Tuple/Tuple.cpp
)

target_link_libraries(vecql_tuple PUBLIC vecql_field)

target_include_directories(vecql_tuple PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
)

target_compile_options(vecql_tuple PRIVATE
    -Wall -Wextra -Wpedantic
)

# Storage Library
add_library(vecql_storage
    src/Storage/Page/Page/Page.cpp
)

target_link_libraries(vecql_storage PUBLIC vecql_tuple)

target_include_directories(vecql_storage PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
)

target_compile_options(vecql_storage PRIVATE
    -Wall -Wextra -Wpedantic
)

# Field Demo
add_executable(vecql_field_demo
    src/Storage/Page/Field/Main.cpp
)

target_link_libraries(vecql_field_demo PRIVATE vecql_field)

# Page Demo
add_executable(vecql_page_demo
    src/Storage/Page/Page/Main.cpp
)

target_link_libraries(vecql_page_demo PRIVATE vecql_storage)

target_compile_options(vecql_field_demo PRIVATE -Wall -Wextra -Wpedantic)
target_compile_options(vecql_page_demo PRIVATE -Wall -Wextra -Wpedantic)
