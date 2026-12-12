# Executable
add_executable(receiver
        msgQ_receiver.cpp
)

# Header files
target_include_directories(receiver
    PRIVATE ${CMAKE_SOURCE_DIR}/include
)

# Compiler warnings
target_compile_options(receiver
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

# POSIX threads
find_package(Threads REQUIRED)

target_link_libraries(receiver
    PRIVATE
        Threads::Threads
        rt
)
