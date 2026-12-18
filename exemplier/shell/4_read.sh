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

# A simple script to read some input.

echo -n "Enter the name of the file to remove: "
read -r filename      # -r: a backslash in the name is kept as is
if [ ! -e "${filename}" ]; then
    echo "${filename}: no such file." >&2
    exit 1
fi
# rm returns 0 even when the user answers "n": check the file itself
rm -i -- "${filename}"
if [ ! -e "${filename}" ]; then
    echo "File has been removed."
else
    echo "File removal was cancelled or failed."
fi
