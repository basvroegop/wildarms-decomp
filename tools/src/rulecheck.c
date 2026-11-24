/* rulecheck.c -- the code-rules checker over src/ (*.c) and include/ (*.h).

   usage: rulecheck [-q]
   One line per finding: file:line: Rnn [match|advisory] function: message.
   -q prints only [match] findings. Exit status 1 if any [match] finding. */
#include "common.h"

#include <string.h>

int main(int argc, char **argv)
{
    int quiet = argc > 1 && !strcmp(argv[1], "-q");
    strvec_t orig = {0};
    read_name_list("config/original_asm.txt", &orig);
    ruleset_t rs;
    rules_run(&rs, &orig);
    int nm = 0, na = 0;
    for (int i = 0; i < rs.nf; i++) {
        const finding_t *x = &rs.f[i];
        if (x->is_match)
            nm++;
        else
            na++;
        if (quiet && !x->is_match)
            continue;
        printf("%s:%d: %s [%s] %s: %s\n", x->file, x->line, x->rule, x->is_match ? "match" : "advisory",
               x->func ? x->func : "-", x->msg);
    }
    fprintf(stderr, "rulecheck: %d files, %d [match] findings, %d advisory\n", rs.nfiles, nm, na);
    return nm ? 1 : 0;
}
