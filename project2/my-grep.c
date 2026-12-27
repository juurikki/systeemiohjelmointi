/* 
CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi 
Harjoitusprojekti 2: Unix Utilities - my-grep

Mikko Jutila 2026
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

void grep(char* searchterm, char* filename);

int main(int argc, char* argv[]) { // usage: my-grep <searchterm> [file ...]

    if (argc < 2) {
        fprintf(stderr, "my-grep: searchterm [file ...]\n");
        exit(1);
    }

    char* searchterm = argv[1];

    if (argc == 2) {
        grep(searchterm, NULL);
    }

    for (int i = 2; i < argc; i++) { // loop through the filenames given as args
        grep(searchterm, argv[i]);
    }

    exit(0);
}

void grep(char* searchterm, char* filename) {
        // read the file
        FILE *readfile;
        if (filename == NULL) { readfile = stdin; }
        else { readfile = fopen(filename, "r"); }

        if (readfile == NULL) {
            fprintf(stderr, "my-grep: cannot open file\n");
            exit(1);
        }

        size_t mem = 0; // size of memory that getline allocates
        char *line = NULL;
        
        while (true) {
            // read a line from input file/stream

            if (getline(&line, &mem, readfile) == -1) { // getline returns -1 in case of EOF or error
                if (feof(readfile)) {break;} // in case of EOF, break out of the getline loop
                if (errno == ENOMEM) { // in case of malloc error, announce the error and exit with code 1
                    fprintf(stderr, "my-grep: error allocating memory\n");
                    exit(1);
                }
                // if we get here, there was some other error. announce that and exit with code 1
                fprintf(stderr, "my-grep: unknown error\n");
                exit(1);
            }

            if (strstr(line, searchterm) != NULL) { // strstr returns a non-null only if the searchterm is found
                // if the searchterm is an empty string, all lines will match.
                printf("%s", line);
            }
        }
        free(line);
        fclose(readfile);
}

/* eof */
