break range.c:36 if i % 5 == 0
commands
    silent
    printf "@@@ %ld %ld %ld %ld\n", start, end, step, i
    continue
end
run 1 12 > /dev/null