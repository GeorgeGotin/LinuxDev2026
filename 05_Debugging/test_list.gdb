break range.c:36 if counter >= 28 && counter <= 35
commands
    silent
    printf "@@@ %ld %ld %ld %ld\n", start, end, step, i
    continue
end
run -100 100 3 > /dev/null