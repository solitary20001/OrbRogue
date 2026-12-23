#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT
g++ -std=c++17 -O1 tests/check.cpp CppCLR_WinFormsProject1/Model/*.cpp CppCLR_WinFormsProject1/Core/*.cpp -o "$bin"
"$bin"
