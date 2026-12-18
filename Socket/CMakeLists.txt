cmake_minimum_required(VERSION 3.16)

project(unix_socket_demo LANGUAGES C)

set(CMAKE_BUILD_TYPE Debug)

# Reusable executable function
function(add_ipc_executable target_name source_file)

    add_executable(${target_name}
        ${source_file}
    )

endfunction()

# Discover C source files
file(GLOB_RECURSE C_FILES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
)

# Discover C++ source files
file(GLOB_RECURSE CPP_FILES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

# Create C executables
foreach(source_file IN LISTS C_FILES)

    cmake_path(GET source_file STEM target_name)

    add_ipc_executable(${target_name} "${source_file}")

endforeach()

# Create C++ executables
foreach(source_file IN LISTS CPP_FILES)

    cmake_path(GET source_file STEM target_name)

    add_ipc_executable(${target_name} "${source_file}")

endforeach()