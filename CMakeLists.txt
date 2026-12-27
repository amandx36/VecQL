cmake_minimum_required(VERSION 3.16)

project(VecQL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(vecql_field
    src/Storage/Page/Field/field.cpp
    src/Storage/Page/Field/fieldConstruction.cpp
    src/Storage/Page/Field/fieldComprasion.cpp
    src/Storage/Page/Field/fieldSerializeAndDeserialize.cpp
)
target_include_directories(vecql_field PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Include")
target_compile_options(vecql_field PRIVATE -Wall -Wextra -Wpedantic)

add_executable(vecql_field_demo src/Storage/Page/Field/main.cpp)
target_link_libraries(vecql_field_demo PRIVATE vecql_field)
target_compile_options(vecql_field_demo PRIVATE -Wall -Wextra -Wpedantic)
