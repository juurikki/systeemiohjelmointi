/* 
CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi 
Harjoitusprojekti 2: Unix Utilities - my-unzip

Mikko Jutila 2026
*/

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>

int main(int argc, char* argv[]) { // usage: my-zip <file1> [file2 ...] [> output-file]

    if (argc < 2) { // too few arguments -> print error and exit with code 1
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) { // loop through the filenames given as args
        // read the file
        FILE *fileptr = fopen(argv[i], "r");
        if (fileptr == NULL) {
            fprintf(stderr, "my-zip: cannot open file\n");
            exit(1);
        }
        
        while (!feof(fileptr)) {
            uint32_t runlen;
            uint8_t ch;

            // read run-length packet from file
            fread(&runlen, sizeof(runlen), 1, fileptr);
            fread(&ch, sizeof(ch), 1, fileptr);

            for (int i = 0; i < runlen; i++) { printf("%c", ch); }
        }

        fclose(fileptr);
    }

    exit(0);
}

/* eof */
