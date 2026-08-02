#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
test_dir="$(mktemp -d "${TMPDIR:-/tmp}/cloudexify-p2.XXXXXX")"

cleanup() {
    case "$(basename "$test_dir")" in
        cloudexify-p2.*) rm -rf -- "$test_dir" ;;
    esac
}
trap cleanup EXIT

cp -R "$project_dir/data" "$test_dir/data"
g++ -std=c++17 -Wall -Wextra -pedantic "$project_dir/main.cpp" -o "$test_dir/student_system"

(
    cd "$test_dir"
    NO_COLOR=1 CLOUDEXIFY_NO_CLEAR=1 ./student_system <<'INPUT' > smoke-output.txt

3
1

5

7
101
1
90

0
4
3

0
5
5

0
0
INPUT
)

grep -Fq "LIVE CLASS DASHBOARD" "$test_dir/smoke-output.txt"
grep -Fq "50.0%" "$test_dir/smoke-output.txt"
grep -Fq "EARLY-WARNING CENTER" "$test_dir/smoke-output.txt"
grep -Fq "Math below 40" "$test_dir/smoke-output.txt"
grep -Fq "Required Math score: 88/100" "$test_dir/smoke-output.txt"
grep -Fq "Spreadsheet-ready CSV" "$test_dir/smoke-output.txt"
grep -Fq "AUDIT TRAIL" "$test_dir/smoke-output.txt"
grep -Fq "Risk Signal" "$test_dir/data/students_export.csv"
grep -Fq "Ayesha Khan" "$test_dir/data/students_export.csv"

echo "All Scholar Command Center smoke tests passed."
