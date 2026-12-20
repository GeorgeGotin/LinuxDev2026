#include "config.h"

#include <stdio.h>
#include <rhash.h>
#include <string.h>
#include <stdlib.h>
#include <strings.h>
#include <ctype.h>

#ifdef HAVE_LIBREADLINE
#include <readline/readline.h>
#endif

void
process(char *line)
{
    char *algorithm = strtok(line, " \t\n");
    char *arg = strtok(NULL, " \t\n");

    if (!algorithm) {
        return;
    }

    if (!arg) {
        fprintf(stderr, "Missing argument\n");
        return;
    }

    unsigned int id;

    if (strcasecmp(algorithm, "MD5") == 0) {
        id = RHASH_MD5;
    } else if (strcasecmp(algorithm, "SHA1") == 0) {
        id = RHASH_SHA1;
    } else if (strcasecmp(algorithm, "TTH") == 0) {
        id = RHASH_TTH;
    } else {
        fprintf(stderr, "Unknown algorithm: %s\n", algorithm);
        return;
    }

    unsigned char digest[64];
    char output[130];
    int result;

    if (arg[0] == '"') {
        arg++;

        size_t len = strlen(arg);
        if (len > 0 && arg[len - 1] == '"') {
            arg[--len] = '\0';
        }

        result = rhash_msg(id, arg, len, digest);
    } else {
        result = rhash_file(id, arg, digest);
    }

    if (result < 0) {
        fprintf(stderr, "Cannot calculate hash: %s\n", arg);
        return;
    }

    int flags = isupper((unsigned char) algorithm[0]) ? RHPR_HEX : RHPR_BASE64;

    size_t len = rhash_print_bytes(output, digest, rhash_get_digest_size(id), flags);

    output[len] = '\0';
    puts(output);
}

int
main(void)
{
    rhash_library_init();

#ifdef HAVE_LIBREADLINE
    char *line;

    while ((line = readline("")) != NULL) {
        process(line);
        free(line);
    }
#else
    char *line = NULL;
    size_t capacity = 0;

    while (getline(&line, &capacity, stdin) != -1) {
        process(line);
    }

    free(line);
#endif

    return 0;
}