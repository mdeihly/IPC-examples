
#!/bin/bash

set -e

g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror pipe.cpp -o pipe_exe

echo "Build successful: ./pipe_exe"
