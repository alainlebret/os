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


# A script to demonstrate testing an expression and arithmetic operations

echo -n "Enter an integer value x such as: 1 < x < 10 : "
read -r x

# Stop at once if the input is not an integer (otherwise: "integer expression expected")
# No leading zero: inside $(( )), Bash would read 010 in base 8, and reject 08
if ! [[ $x =~ ^(0|-?[1-9][0-9]*)$ ]]; then
    echo "Bad choice! '$x' is not an integer without leading zeros." >&2
    exit 1
fi

if [ "$x" -lt 10 ]
then
  if [ "$x" -gt 1 ]
  then 
    echo "$x*$x=$((x*x))"
  else 
    echo "Bad choice! The number must be higher than 1."
  fi
else
  echo "Bad choice! The number must be lower than 10."
fi
