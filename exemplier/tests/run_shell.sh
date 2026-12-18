#!/usr/bin/env bash
# Copyright (C) 1995-2026 Alain Lebret
# SPDX-License-Identifier: Apache-2.0
#
# Runs some scripts of shell/ with a fixed keyboard input, from an empty
# directory, and checks that a line of their output contains a given text.
# Prints one line per script and exits with 1 if any of them failed.
#
# Usage: tests/run_shell.sh

set -u
cd "$(dirname "$0")/../shell" || exit 2
scripts=$PWD
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp" || exit 2
failed=0
passed=0

# run <expected text> <input> <script> [arguments...]
run() {
    local expected=$1 input=$2 script=$3 output status
    shift 3
    output=$(printf '%s' "$input" | bash "$scripts/$script" "$@" 2>&1)
    status=$?
    if [ "$status" -eq 0 ] && grep -Fq -- "$expected" <<<"$output"; then
        echo "ok      $script $*"
        passed=$((passed + 1))
    else
        echo "FAILED  $script $* (exit status $status, expected: $expected)"
        sed 's/^/        | /' <<<"$output" | tail -n 20
        failed=$((failed + 1))
    fi
}

touch old.txt document.txt draft~

run "Temporary files are removed!" "" 2_clean.sh
run "PI is 3.14159" "" 3_variables_01.sh
run "File has been removed." $'old.txt\ny\n' 4_read.sh
run "((8 * 2 + 3)) = 19" "" 6_arithmetic_01.sh
run "Remainder: 2" $'17\n5\n' 6_arithmetic_02.sh
run "7*7=49" $'7\n' 7_exp02_number_4.sh
run "trash/document.txt" "" 8_parameters.sh document.txt
run "x = 3" $'3\n' 9_case.sh
run "Function executed successfully." "" 11_function_01.sh
run "The sum from 1 to 10 is: 55" $'10\n' 11_while_01.sh
run "contains 6 elements" "" 12_arrays.sh

if [ -e 'draft~' ] || [ -e old.txt ] || [ ! -f trash/document.txt ]; then
    echo "FAILED  files left by 2_clean.sh, 4_read.sh or 8_parameters.sh"
    failed=$((failed + 1))
fi

echo "run_shell: $passed passed, $failed failed"
[ "$failed" -eq 0 ]
