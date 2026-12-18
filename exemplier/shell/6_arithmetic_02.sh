#!/bin/bash

#
# ENSICAEN
# 6 Boulevard Maréchal Juin
# F-14050 Caen Cedex
#
# Unix System Programming Examples / Exemplier de programmation système Unix
# "Shell bash" / "Interpréteur de commandes bash"
#
# Copyright (C) 1995-2026 Alain Lebret
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#    http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

# Another simple script to show some arithmetic operations

echo -n "Enter the first number: "; read -r x
echo -n "Enter the second number: "; read -r y

# Integers only (an optional minus sign, then digits). No leading zero: inside
# $(( )), Bash would read 010 in base 8, and reject 08
integer='^(0|-?[1-9][0-9]*)$'
if ! [[ $x =~ $integer && $y =~ $integer ]]; then
    echo "Integers without leading zeros are expected." >&2
    exit 1
fi
if [ "$y" -eq 0 ]; then
    echo "Division by zero: the second number must not be 0." >&2
    exit 1
fi

# Inside $(( )), variables can be written without $
sum=$((x + y))
difference=$((x - y))
product=$((x * y))
ratio=$((x / y))
remainder=$((x % y))

# Displaying results
echo "Sum: $sum"
echo "Difference: $difference"
echo "Product: $product"
echo "Ratio: $ratio"
echo "Remainder: $remainder"

