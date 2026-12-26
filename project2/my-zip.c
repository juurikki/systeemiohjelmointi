/* 
CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi 
Harjoitusprojekti 2: Unix Utilities - my-zip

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

        // initialize the run length and content variables
        uint8_t last_ch;
        int c = fgetc(fileptr);
        if (c != EOF) {
            last_ch = (uint8_t) c;}
        else {break;} // EOF might be right at the very start

        uint32_t runlen = 1;
        
        while (true) {
            int c = fgetc(fileptr); // this has to be int to catch EOF value

            if (c == last_ch) { // if it's the same character, just increment the counter.
                if (runlen == UINT32_MAX) { // if the run length is about to overflow, write a max-length run and start a new one
                    fwrite(&runlen, sizeof(uint32_t), 1, stdout); // run length as 32-bit unsigned integer
                    fwrite(&last_ch, sizeof(uint8_t), 1, stdout); // run content as 8-bit character
                    // if you have a file that triggers this condition, what are you doing?
                    runlen = 1;
                } else { runlen += 1; }
            } 
            else {
                // character changed, encode the previous run to stdout (piped to an output file if the user wants)
                fwrite(&runlen, sizeof(uint32_t), 1, stdout); // run length as 32-bit unsigned integer
                fwrite(&last_ch, sizeof(uint8_t), 1, stdout); // run content as 8-bit character

                // check for EOF, break out of encoding loop if so.
                if (c == EOF) {break;}

                // start counting a new run
                runlen = 1;
                last_ch = (uint8_t) c;
            }
        }

        fclose(fileptr);
    }

    exit(0);
}

/* eof */
