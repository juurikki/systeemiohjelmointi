/* 
CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi 
Harjoitusprojekti 1: Warmup to C and Unix programming

Mikko Jutila 2026
*/

#include <stdio.h>
#include <stdlib.h>

struct line {
    fpos_t pos;
    struct line* next;
};

int main(int argc, char* argv[]) {
    FILE *outfile;
    FILE *infile;

    if (argc > 3) {
        printf("Too many arguments.\n");
        printf("Usage: reverse [input-file] [output-file]\n");
        exit(1);
    }

    if (argc > 2) {
        outfile = fopen(argv[2], "w");
        if (outfile == NULL) {
            printf("Failed to open output file '%s'.\n", argv[2]);
            exit(1);
        }
        printf("Opened output file '%s'.\n", argv[2]);
    } else {
        outfile = stdout;
        printf("Opened stdout for output.\n");
    }
    
    if (argc > 1) {
        infile = fopen(argv[1], "r");
        if (infile == NULL) {
            printf("Failed to open input file '%s'.\n", argv[1]);
            exit(1);
        }
        printf("Opened input file '%s'.\n", argv[1]);
    } else {
        infile = stdin;
        printf("Opened stdin for input.\n");
    }

    char ch;
    while ((ch = fgetc(infile)) != EOF) {
        fputc(ch, outfile);
    }

    exit(0);
}
