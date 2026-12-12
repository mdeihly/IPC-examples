#!/bin/bash
set -e

# Install dependencies (first time only)
sudo apt update
sudo apt install -y build-essential cmake libboost-dev libboost-system-dev

# Clean previous build
rm -rf build

# Configure
cmake -S . -B build

# Build
cmake --build build -j$(nproc)