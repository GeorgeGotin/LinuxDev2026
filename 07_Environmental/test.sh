#!/bin/bash

set -eo pipefail

expected=$(printf 'abc' | md5sum | cut -d ' ' -f1)
actual=$(printf 'MD5 "abc"\n' | ./rhasher | tail -n 1)
test "$actual" = "$expected"

expected=$(printf 'abc' | sha1sum | cut -d ' ' -f1)
actual=$(printf 'SHA1 "abc"\n' | ./rhasher | tail -n 1)
test "$actual" = "$expected"

file=$(mktemp)
trap 'rm -f "$file"' EXIT
printf abc > "$file"

expected=$(md5sum "$file" | cut -d ' ' -f1)
actual=$(printf 'MD5 %s\n' "$file" | ./rhasher | tail -n 1)
test "$actual" = "$expected"

expected=$(sha1sum "$file" | cut -d ' ' -f1)
actual=$(printf 'SHA1 %s\n' "$file" | ./rhasher | tail -n 1)
test "$actual" = "$expected"