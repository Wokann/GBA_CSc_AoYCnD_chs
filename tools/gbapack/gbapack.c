#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Give the table at the front of a package the types and sizes of its payloads.
 * INCBIN_SIZE and INCBIN_Uxx are expanded by the same preprocessor. */
static void declare(char *line)
{
    char type[16], name[128];
    char *eq = strchr(line, '=');
    if (!eq || strncmp(line, "const ", 6))
        return;

    if (sscanf(line, "const %15s %127[A-Za-z0-9_]", type, name) == 2
        && type[0] == 'u' && strstr(eq, "INCBIN_U")) {
        char *paths = strchr(eq, '(');
        char *end = strrchr(eq, ')');
        if (!paths || !end || end < paths) {
            fprintf(stderr, "Invalid INCBIN for %s\n", name);
            exit(1);
        }
        end[1] = '\0';
        printf("extern const %s %s[INCBIN_SIZE%s / sizeof(%s)];\n", type, name, paths, type);
    } else if (!strncmp(line, "const struct ", 13)) {
        *eq = '\0';
        printf("extern %s;\n", line);
    }
}

/* agbcc emits ordinary pointer initializers as .word symbol[+offset].
 * Keep numeric words unchanged. GAS resolves local differences before linking. */
static void relative(char *line, unsigned stride)
{
    static unsigned field;
    char *p = line + strspn(line, " \t");
    if (!strncmp(p, ".word", 5) && isspace((unsigned char)p[5])) {
        p += 5;
        p += strspn(p, " \t");
        if (isalpha((unsigned char)*p) || *p == '_') {
            line[strcspn(line, "\r\n")] = '\0';
            printf("%s - .", line);
            if (field)
                printf(" + %u", field * 4);
            putchar('\n');
            field = (field + 1) % stride;
            return;
        }
    }
    fputs(line, stdout);
}

int main(int argc, char **argv)
{
    char line[8192];
    FILE *file;
    int header = argc == 3 && !strcmp(argv[1], "--declare");
    int triples = argc == 4 && !strcmp(argv[2], "--triples");
    if (!header && !((argc == 3 || triples) && !strcmp(argv[1], "--relative"))) {
        fprintf(stderr, "Usage: gbapack --declare file.c | --relative [--triples] file.s\n");
        return 1;
    }
    file = fopen(argv[argc - 1], "r");
    if (!file) {
        perror(argv[argc - 1]);
        return 1;
    }
    if (header)
        puts("#include \"package.h\"");
    while (fgets(line, sizeof(line), file)) {
        if (!strchr(line, '\n') && !feof(file)) {
            fprintf(stderr, "%s: line too long\n", argv[argc - 1]);
            return 1;
        }
        if (header)
            declare(line);
        else
            relative(line, triples ? 3 : 1);
    }
    return ferror(file) || fclose(file) || fflush(stdout) || ferror(stdout);
}

