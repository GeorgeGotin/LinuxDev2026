#include <stdio.h>

#define ERROR_USAGE 1
#define ERROR_OPEN_INFILE 2
#define ERROR_OPEN_OUTFILE 4
#define ERROR_WRITE_OUTFILE 8
#define ERROR_CLOSE_OUTFILE 16
#define ERROR_CLOSE_INFILE 32
#define ERROR_REMOVE_INFILE 64

int
main(int argc, char *argv[])
{
    unsigned int error = 0;
    const int buf_size = 100000;
    char buf[buf_size];

    if (argc != 3) {
        printf("Usage: %s <infile> <outfile>\n", argv[0]);
        error |= ERROR_USAGE;
        return error;
    }
    FILE *infile = fopen(argv[1], "rb");
    if (!infile) {
        printf("No file %s\n", argv[1]);
        error |= ERROR_OPEN_INFILE;
        return error;
    }
    FILE *outfile = fopen(argv[2], "wb");
    if (!outfile) {
        printf("Cannot create file %s\n", argv[2]);
        error |= ERROR_OPEN_OUTFILE;
        if (EOF == fclose(infile)) {
            printf("Can not close %s\n", argv[1]);
            error |= ERROR_CLOSE_INFILE;
        }
    } else {
        int actual_size;
        while (actual_size = fread(buf, sizeof(buf[0]), buf_size, infile)) {
            int written_size = fwrite(buf, sizeof(buf[0]), actual_size, outfile);
            if (written_size < actual_size) {
                printf("Error occured while writing in %s\n", argv[2]);
                error |= ERROR_WRITE_OUTFILE;
                break;
            }
        }
        if (EOF == fclose(outfile)) {
            printf("Can not close %s\n", argv[2]);
            error |= ERROR_CLOSE_OUTFILE;
        }
        if (EOF == fclose(infile)) {
            printf("Can not close %s\n", argv[1]);
            error |= ERROR_CLOSE_INFILE;
        }
        if (!error) {
            if (EOF == remove(argv[1])) {
                printf("Error while removing %s\n", argv[1]);
                error |= ERROR_REMOVE_INFILE;
            }
        }
    }

    return error;
}