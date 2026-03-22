#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK_SIZE 4096

static void print_usage(const char *prog)
{
    fprintf(stderr, "Verwendung: %s <datei1> <datei2>\n", prog);
}

int main(int argc, char *argv[])
{
    FILE *f1;
    FILE *f2;
    uint8_t b1[CHUNK_SIZE];
    uint8_t b2[CHUNK_SIZE];
    size_t n1;
    size_t n2;
    size_t base = 0;
    int found_diff = 0;

    if (argc != 3) {
        print_usage(argv[0]);
        return 1;
    }

    f1 = fopen(argv[1], "rb");
    if (!f1) {
        fprintf(stderr, "Fehler: Kann %s nicht öffnen: %s\n", argv[1], strerror(errno));
        return 1;
    }

    f2 = fopen(argv[2], "rb");
    if (!f2) {
        fprintf(stderr, "Fehler: Kann %s nicht öffnen: %s\n", argv[2], strerror(errno));
        fclose(f1);
        return 1;
    }

    while (1) {
        size_t max_n;

        n1 = fread(b1, 1, sizeof(b1), f1);
        n2 = fread(b2, 1, sizeof(b2), f2);

        if (ferror(f1) || ferror(f2)) {
            fprintf(stderr, "Fehler: Lesefehler bei einer der Dateien.\n");
            fclose(f1);
            fclose(f2);
            return 1;
        }

        if (n1 == 0 && n2 == 0) {
            break;
        }

        max_n = (n1 > n2) ? n1 : n2;
        for (size_t i = 0; i < max_n; ++i) {
            int has1 = i < n1;
            int has2 = i < n2;
            uint8_t v1 = has1 ? b1[i] : 0;
            uint8_t v2 = has2 ? b2[i] : 0;

            if (!has1 || !has2 || v1 != v2) {
                printf("0x%08zx: ", base + i);
                if (has1) {
                    printf("%02X", v1);
                } else {
                    printf("--");
                }
                printf(" -> ");
                if (has2) {
                    printf("%02X", v2);
                } else {
                    printf("--");
                }
                printf("\n");
                found_diff = 1;
            }
        }

        base += max_n;
    }

    fclose(f1);
    fclose(f2);

    if (!found_diff) {
        printf("Keine Unterschiede gefunden.\n");
    }

    return 0;
}
