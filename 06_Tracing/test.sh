tmp=$(mktemp -d)

head -c 100000 /dev/zero > "$tmp/in"
status=0
strace -P "$tmp/in" -e trace=openat \
    -e inject=openat:error=EACCES:when=1 \
    ./move "$tmp/in" "$tmp/out" || status=$?
test "$status" -eq 2 || exit 1

head -c 100000 /dev/zero > "$tmp/in"
status=0
strace -P "$tmp/out" -e trace=openat \
    -e inject=openat:error=EACCES:when=1 \
    ./move "$tmp/in" "$tmp/out" || status=$?
test "$status" -eq 4 || exit 1

head -c 100000 /dev/zero > "$tmp/in"
status=0
strace -P "$tmp/out" -e trace=write \
    -e inject=write:error=ENOSPC:when=1 \
    ./move "$tmp/in" "$tmp/out" || status=$?
test "$status" -eq 8 || exit 1

head -c 100000 /dev/zero > "$tmp/in"
status=0
strace -P "$tmp/in" -e trace=close \
    -e inject=close:error=EIO:when=1 \
    ./move "$tmp/in" "$tmp/out" || status=$?
test "$status" -eq 32 || exit 1

head -c 100000 /dev/zero > "$tmp/in"
status=0
strace -P "$tmp/out" -e trace=close \
    -e inject=close:error=EIO:when=1 \
    ./move "$tmp/in" "$tmp/out" || status=$?
test "$status" -eq 16 || exit 1

head -c 100000 /dev/zero > "$tmp/in"
status=0
strace -P "$tmp/in" -e trace=unlink \
    -e inject=unlink:error=EACCES:when=1 \
    ./move "$tmp/in" "$tmp/out" || status=$?
test "$status" -eq 64 || exit 1

head -c 100000 /dev/zero > "$tmp/in_PROTECT"
status=0
LD_PRELOAD=./libprotect.so ./move "$tmp/in_PROTECT" "$tmp/out" || status=$?
test "$status" -eq 0 || exit 1
test -f "$tmp/in_PROTECT" || exit 1

echo "OK"