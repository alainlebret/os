#!/usr/bin/env bash
# Copyright (C) 1995-2026 Alain Lebret
# SPDX-License-Identifier: Apache-2.0
#
# Runs the examples listed in tests/examples.txt (build them first with
# `make` in exemplier/). Each one runs from its chapter directory, with
# stdin from /dev/null and a time limit; it must end with exit status 0.
# Prints one line per example and exits with 1 if any of them failed.
#
# Usage: tests/run_examples.sh [seconds]   (default time limit: 20 s)

set -u
cd "$(dirname "$0")/.." || exit 2
limit=${1:-20}

# GNU timeout (Linux), or gtimeout from Homebrew's coreutils (macOS).
if command -v timeout >/dev/null; then
    timeout_cmd=timeout
elif command -v gtimeout >/dev/null; then
    timeout_cmd=gtimeout
else
    echo "run_examples: timeout (GNU coreutils) is needed" >&2
    exit 2
fi

system=$(uname -s)
log=$(mktemp)
tmp=$(mktemp -d)
trap 'rm -rf "$log" "$tmp"' EXIT
failed=0
passed=0
skipped=0

while read -r first rest; do
    case $first in
        "" | "#"*) continue ;;
    esac
    if [ "$first" = "linux:" ]; then
        if [ "$system" != Linux ]; then
            skipped=$((skipped + 1))
            continue
        fi
        read -r first rest <<<"$rest"
    fi
    dir=$first
    read -r program args <<<"$rest"
    args=${args//@TMP@/$tmp}
    # shellcheck disable=SC2086  # the arguments are split on purpose
    (cd "$dir" && "$timeout_cmd" -k 5 "$limit" "./bin/$program" $args </dev/null >"$log" 2>&1)
    status=$?
    if [ "$status" -eq 0 ]; then
        echo "ok      $dir/$program $args"
        passed=$((passed + 1))
    else
        case $status in
            124) reason="time limit of $limit s" ;;
            137) reason="killed" ;;
            *) reason="exit status $status" ;;
        esac
        echo "FAILED  $dir/$program $args ($reason)"
        sed 's/^/        | /' "$log" | tail -n 20
        failed=$((failed + 1))
    fi
done <tests/examples.txt

echo "run_examples: $passed passed, $failed failed, $skipped skipped (Linux only)"
[ "$failed" -eq 0 ]
