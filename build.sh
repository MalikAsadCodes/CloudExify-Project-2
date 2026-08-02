#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$project_dir"

g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_system
echo "Build successful: $project_dir/student_system"

if [[ "${1:-}" != "--build-only" ]]; then
    ./student_system
fi
