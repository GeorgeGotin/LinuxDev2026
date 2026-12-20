/**
 * @file guesser.c
 * @brief Number guesser
 */

#include <stdio.h>
#include <string.h>

#include "config.h"
#include <locale.h>
#include <libintl.h>

/** Translate a message using gettext. */
#define _(s) gettext(s)

/**
 * @brief Convert an integer to roman.
 * @param n Number to convert.
 * @param[out] out Buffer for the resulting string.
 */
void
to_roman(int n, char *out)
{
    int nums[] = {100, 90, 50, 40, 10, 9, 5, 4, 1};
    const char *romans[] = {"C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};

    out[0] = '\0';

    for (int i = 0; i < 9; i++) {
        while (n >= nums[i]) {
            strcat(out, romans[i]);
            n -= nums[i];
        }
    }
}

/**
 * @brief Convert roman to an integer.
 * @param in String containing a roman numeral.
 * @return Converted number or 0 if the input is invalid.
 */
int
from_roman(char *in)
{
    char buf[100];
    for (int i = 1; i < 500; i++) {
        to_roman(i, buf);
        if (strcmp(buf, in) == 0) {
            return i;
        }
    }
    return 0;
}

/** @brief Print help. */
void
help(void)
{
    printf(_("Usage: guesser [OPTION]...\n"
             "Guess a number from 1 to 100.\n\n"
             "  -r           use Roman numerals\n"
             "  --help       show this\n"
             "  --version    show version\n"));
}

/** @brief Print version. */
void
version(void)
{
    printf("%s %s\n", PACKAGE_NAME, PACKAGE_VERSION);
}

/**
 * @brief Run the guessing.
 * @param argc Number of arguments.
 * @param argv Arguments.
 * @return 0 on success, 1 on failure.
 */
int
main(int argc, char **argv)
{
    setlocale(LC_ALL, "");
    bindtextdomain(PACKAGE, LOCALEDIR);
    textdomain(PACKAGE);

    char roman = 0;

    if (argc > 1) {
        for (int idx = 1; idx < argc; idx++) {
            if (strcmp(argv[idx], "--help") == 0) {
                help();
                return 0;
            }
            if (strcmp(argv[idx], "--version") == 0) {
                version();
                return 0;
            }
            if (strcmp(argv[idx], "-r") == 0) {
                roman = 1;
            }
        }
    }

    int low = 1, high = 100;
    char line[12];
    if (roman) {
        printf(_("Hello, I'm here to guess your number. Think of one between I and C.\n"));

    } else {
        printf(_("Hello, I'm here to guess your number. Think of one between 1 and 100.\n"));
    }
    while (low != high) {
        int mid = (high + low) / 2;
        if (roman) {
            to_roman(mid, line);
        } else {
            snprintf(line, sizeof(line), "%d", mid);
        }
        printf(_("Is your number greater than %s? %s/%s\n"), line, _("Yes"), _("No"));
        if (fgets(line, sizeof(line), stdin) != NULL) {
            if (strcmp(line, _("Yes\n")) == 0) {
                low = mid + 1;
            } else if (strcmp(line, _("No\n")) == 0) {
                high = mid;
            } else {
                fprintf(stderr, "%s\n", _("Invalid answer."));
            }
        } else {
            printf(_("Noooo, I haven't finished yet!!!\n"));
            return 1;
        }
    }
    if (roman) {
        to_roman(low, line);
    } else {
        snprintf(line, sizeof(line), "%d", low);
    }
    printf(_("Your number is %s!\n"), line);

    return 0;
}