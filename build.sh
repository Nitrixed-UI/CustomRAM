#!/bin/bash

set -e

cd "$(dirname "$0")"

mkdir -p errors

# Clear previous error log
> errors/errors.log

# Log stderr while still displaying it in the terminal
exec 2> >(tee -a errors/errors.log >&2)

cmake -S . -B build
cmake --build build --parallel

clear

echo "Build complete."
echo "Running RAM..."
echo "----------------------------------------------"

./build/RAM