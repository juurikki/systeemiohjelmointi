/* 
CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi 
Harjoitusprojekti 1: Warmup to C and Unix programming

Mikko Jutila 2026
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct line {
    char*        text; // content of the line
    struct line* next; // pointer to the next line on the list
} LINE;

int main(int argc, char* argv[]) {
    FILE *outfile; // output file/stream
    FILE *infile;  //  input file/stream
    LINE *topline = NULL; // first element of stack-like linked list

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc > 2) {
        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "error: input and output file must differ\n");
            exit(1);
        }
        outfile = fopen(argv[2], "w");
        if (outfile == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
    } else {
        outfile = stdout;
    }

    if (argc > 1) {
        infile = fopen(argv[1], "r");
        if (infile == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    } else {
        infile = stdin;
    }

    while (true) { 
        // read input lines into a linked list (appending lines to start of list)

        // read a line from input file/stream
        size_t mem = 0; // size of memory that getline allocates
        char *text = NULL;

        if (getline(&text, &mem, infile) == -1) {
            if (ferror(infile)) {
                fprintf(stderr, "error: error reading file\n");
                exit(1);
            }
            break;
        }

        // strip newline (to make the last line behave the same with or without a \n at the end)
        text[strcspn(text, "\n")] = '\0';

        // add a new line to the beginning of list
        LINE *newline;
        if ((newline = malloc(sizeof(LINE))) == NULL) {
            fprintf(stderr, "error: malloc failed\n");
            exit(1);
        }
        newline->text = text;
        newline->next = topline;
        topline = newline;
    }

    while (topline != NULL) {
        // pop top line off stack
        LINE *poppedline = topline;
        topline = topline->next;

        // write line to output file/stream
        fprintf(outfile, "%s\n", poppedline->text);

        // free memory
        free(poppedline->text);
        free(poppedline);
    }

    exit(0);
}

/* eof */
