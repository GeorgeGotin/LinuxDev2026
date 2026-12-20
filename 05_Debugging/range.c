#include <stdio.h>
#include <stdlib.h>

const char *HELP_MESSAGE = "Usage ./range [n1] [n2] [n3]\nif no params - this text\nif one param - 0, ..., n1-1\nif "
                           "two params - n1, .., n2-1\nif three params - n1, .., n2-1 step n3";

int
main(int argc, char *argv[])
{
    int start = 0;
    int end = -1;
    int step = 1;
    if (argc == 1) {
        printf("%s\n", HELP_MESSAGE);
        return 0;
    } else if (argc == 2) {
        end = atoi(argv[1]);
    } else if (argc == 3) {
        start = atoi(argv[1]);
        end = atoi(argv[2]);
    } else if (argc == 4) {
        start = atoi(argv[1]);
        end = atoi(argv[2]);
        step = atoi(argv[3]);
    } else {
        printf("%s\n", HELP_MESSAGE);
        return 1;
    }

    if (step == 0) {
        printf("Step cannot be zero\n");
        return 1;
    }

    for (long long i = start, counter = 1; (i < end && step > 0) || (i > end && step < 0); i += step, counter++) {
        printf("%lld\n", i);
    }

    return 0;
}