cmake_minimum_required(VERSION 3.10)
project(7945db_cpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenSSL for encryption/decryption
find_package(OpenSSL REQUIRED)

# Include directories
include_directories(include)
include_directories(${OPENSSL_INCLUDE_DIR})

# 1. Compiler Executable (Replaces interpreter.js automatic execution)
add_executable(7945db_compiler src/Interpreter7945.cpp src/compiler_main.cpp)
target_link_libraries(7945db_compiler)

# 2. Custom Command to generate database.hpp and database.cpp from database.7945d at build-time
add_custom_command(
    OUTPUT ${CMAKE_CURRENT_SOURCE_DIR}/include/database.hpp ${CMAKE_CURRENT_SOURCE_DIR}/src/database.cpp
    COMMAND 7945db_compiler
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    DEPENDS 7945db_compiler ${CMAKE_CURRENT_SOURCE_DIR}/database.7945d
    COMMENT "Generating database source files from database.7945d"
)

# 3. Library for the Database (For external projects to link against)
add_library(7945db SHARED
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database.cpp
)
target_link_libraries(7945db PUBLIC OpenSSL::Crypto)
target_include_directories(7945db PUBLIC include)
add_dependencies(7945db 7945db_compiler)

# 4. Reference Implementation / Example
add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE 7945db)
