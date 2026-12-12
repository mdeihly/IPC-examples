# Executable
add_executable(sender
        msgQ_sender.cpp
)

# Header files
target_include_directories(sender
    PRIVATE ${CMAKE_SOURCE_DIR}/include
)

# Compiler warnings
target_compile_options(sender
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

# POSIX threads
find_package(Threads REQUIRED)

target_link_libraries(sender
    PRIVATE
        Threads::Threads
        rt
)
