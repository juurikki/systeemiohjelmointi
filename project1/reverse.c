/* 
CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi 
Harjoitusprojekti 1: Warmup to C and Unix programming

Mikko Jutila 2026
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct LINE {
    char*        text; // the text 
    struct LINE* next; // pointer to the next line on the list
} line;

int main(int argc, char* argv[]) {
    FILE *outfile; // output file/stream
    FILE *infile; // input file/stream
    line *topline = NULL; // first element of stack-like linked list

    if (argc > 3) {
        printf("usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc > 2) {
        outfile = fopen(argv[2], "w");
        if (outfile == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
        printf("Opened output file '%s'\n", argv[2]);
    } else {
        outfile = stdout;
        printf("Opened stdout for output.\n");
    }
    
    if (argc > 1) {
        infile = fopen(argv[1], "r");
        if (infile == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
        printf("Opened input file '%s'.\n", argv[1]);
    } else {
        infile = stdin;
        printf("Opened stdin for input.\n");
    }

    while (true) { 
        // read input lines into a linked list (appending lines to start of list)

        // read a line from input file/stream
        size_t n = 0;
        char *text = NULL;

        if (getline(&text, &n, infile) == -1) {
            free(text);
            break;
        }

        // add a new line to the beginning of list
        line *newline = malloc(sizeof(line));
        newline->text = text;
        newline->next = topline;
        topline = newline;
    }

    while (topline != NULL) {
        // pop top line off stack
        line *poppedline = topline;
        topline = topline->next;

        // write line to output file/stream
        fprintf(outfile, "%s", poppedline->text);

        // free memory
        free(poppedline->text);
        free(poppedline);
    }

    exit(0);
}
