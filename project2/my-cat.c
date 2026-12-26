/* 
CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi 
Harjoitusprojekti 2: Unix Utilities - my-cat

Mikko Jutila 2026
*/

#define BUFFER_SIZE 100

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]) { // this takes any number of filenames as arguments and prints them to stdout. with no arguments it simply prints nothing and exits with code 0.
    char buffer[BUFFER_SIZE];

    for (int i = 1; i < argc; i++) { // loop through the filenames in argv, starting from 1 (argv[0] is the my-cat command itself, the rest are arguments)
        FILE *readfile = fopen(argv[i], "r");
        if (readfile == NULL) {
            fprintf(stderr, "error: failed to open file '%s'.\n", argv[i]);
            exit(1);
        }

        while (fgets(buffer, BUFFER_SIZE, readfile) != NULL) { // read text into buffer, until EOF is reached.
            printf("%s", buffer);
        }

        fclose(readfile);
    }

    exit(0);
}

/* eof */
