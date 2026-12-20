#include <dlfcn.h>
#include <string.h>

typedef int (*remove_type)(const char *);

int
remove(const char *path)
{
    if (strstr(path, "PROTECT")) {
        return 0;
    }
    return ((remove_type) (dlsym(RTLD_NEXT, "remove")))(path);
}