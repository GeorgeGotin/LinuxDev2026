#include <stdio.h>
#include <string.h>

#include "config.h"
#include <locale.h>
#include <libintl.h>

#define _(s) gettext(s)

int
main()
{
    setlocale(LC_ALL, "");
    bindtextdomain(PACKAGE, LOCALEDIR);
    textdomain(PACKAGE);

    int low = 1, high = 100;
    char line[10];
    printf(_("Hello, I'm here to guess your number. Think of one between 1 and 100.\n"));
    while (low != high) {
        int mid = (high + low) / 2;
        printf(_("Is your number greater than %d? %s/%s\n"), mid, _("Yes"), _("No"));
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
    printf(_("Your number is %d!\n"), low);

    return 0;
}