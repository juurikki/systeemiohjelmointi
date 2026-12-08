/* 
CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi 
Harjoitusprojekti 1: Warmup to C and Unix programming

Mikko Jutila 2026
*/

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc > 3) {
        printf("Too many arguments.\n");
        printf("Usage: reverse [input-file] [output-file]\n");
        exit(1);
    }

    if (argc > 2) {
        FILE *outfile = fopen(argv[2], "w");
        if (ferror(outfile)) {
            printf("Failed to open output file '%s'.", argv[2]);
            exit(1);
        }
    } else {
        FILE *outfile = stdout;
    }

    if (argc > 1) {
        FILE *infile = fopen(argv[1], "r");
        if (ferror(infile)) {
            printf("Failed to open input file '%s'.", argv[1]);
            exit(1);
        }
    } else {
        FILE *infile = stdin;
    }

    exit(0);
}
