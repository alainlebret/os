#!/usr/bin/env bash
# Copyright (C) 1995-2026 Alain Lebret
# SPDX-License-Identifier: Apache-2.0
#
# Runs the servers of interprocess/ with their clients (build them first with
# `make` in exemplier/) and checks the answers: echo servers on the port 5001
# of this machine, then mkfifo_server.
# Prints one line per test and exits with 1 if any of them failed.
#
# Usage: tests/run_servers.sh

set -u
cd "$(dirname "$0")/../interprocess" || exit 2
sockets=$PWD/sockets/bin
pipes=$PWD/pipes/bin

# GNU timeout (Linux), or gtimeout from Homebrew's coreutils (macOS).
if command -v timeout >/dev/null; then
    timeout_cmd=timeout
elif command -v gtimeout >/dev/null; then
    timeout_cmd=gtimeout
else
    echo "run_servers: timeout (GNU coreutils) is needed" >&2
    exit 2
fi

server=
tmp=$(mktemp -d)

stop_server() {
    if [ -n "$server" ]; then
        kill "$server" 2>/dev/null
        wait "$server" 2>/dev/null
        server=
    fi
}
trap 'stop_server; rm -rf "$tmp"' EXIT
cd "$tmp" || exit 2
failed=0
passed=0

start_server() {
    "$@" >server.log 2>&1 &
    server=$!
}

# ask <input> <client> [arguments...]: puts the answer of the client in
# $answer. The server needs some time to start: the client is launched again
# until it succeeds, at most 20 times.
ask() {
    local input=$1
    shift
    for _ in {1..20}; do
        if answer=$(printf '%s' "$input" | "$timeout_cmd" 5 "$@" 2>client.log); then
            return 0
        fi
        sleep 0.2
    done
    return 1
}

# check <name> <expected>: compares it with $answer. The server must still run,
# otherwise another program has answered on the same port.
check() {
    if [ "$answer" = "$2" ] && kill -0 "$server" 2>/dev/null; then
        echo "ok      $1"
        passed=$((passed + 1))
    else
        echo "FAILED  $1 (expected: '$2', received: '$answer')"
        sed 's/^/        | /' server.log client.log | tail -n 20
        failed=$((failed + 1))
    fi
}

two_lines=$'hello\nsecond line\n'
two_echoes=$'echo: hello\necho: second line'

for name in echo_server_iterative echo_server_concurrent echo_server_poll; do
    start_server "$sockets/$name"
    ask "$two_lines" "$sockets/echo_client" 127.0.0.1
    check "$name" "$two_echoes"
    if [ "$name" != echo_server_iterative ]; then
        # A client that is connected and silent does not delay the others
        exec 3<>/dev/tcp/127.0.0.1/5001
        ask "$two_lines" "$sockets/echo_client" 127.0.0.1
        check "$name with a silent client" "$two_echoes"
        exec 3>&-
    fi
    stop_server
done

start_server "$sockets/udp_echo_server"
ask "" "$sockets/udp_echo_client" 127.0.0.1 hello
check udp_echo_server "echo: hello"
stop_server

# The FIFOs are created in the current directory. The server ends by itself
# when it receives "Pouce!".
start_server "$pipes/mkfifo_server"
ask $'6 * 7\n1 / 0\nPouce!\n' "$pipes/mkfifo_client"
results=$(printf '%s\n' "$answer" | sed -n 's/^Server -> //p' | tr '\n' ' ')
wait "$server"
status=$?
server=
if [ "$results" = "42 NaN OK " ] && [ "$status" -eq 0 ] && [ ! -e cli2serv ]; then
    echo "ok      mkfifo_server"
    passed=$((passed + 1))
else
    echo "FAILED  mkfifo_server (answers: '$results', exit status $status)"
    failed=$((failed + 1))
fi

echo "run_servers: $passed passed, $failed failed"
[ "$failed" -eq 0 ]
