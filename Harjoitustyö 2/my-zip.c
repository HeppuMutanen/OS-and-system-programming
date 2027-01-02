#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

long int file_compressor(FILE* handle, unsigned char **compressed_file) {
    ssize_t char_amount;
    char *row = NULL;
    size_t row_len = 0;
    static long int current_position = 0;
    static int malloc_flag = 0;
    uint32_t char_match = 1;
    static uint32_t last_char_match = 1;
    int bitstatus = 0;
    static char last_found_char;


    //looping throught the lines of the file and individual characters to add to the array
    while((char_amount = getline(&row, &row_len, handle)) != -1) {

        /* checking if last rows last character matches the new rows first character
        if it does, continue to count the same character from the new row + old row*/
        if (last_found_char == row[0]) {

            *compressed_file = realloc(*compressed_file, current_position);
            if (*compressed_file == NULL) {
                fprintf(stderr, "realloc failed\n");
                exit(1);
            }
            char_match += last_char_match;
            current_position -= 5;
        } else {
            last_char_match = 0;
        }
        
        for (int i = 0; i < char_amount; i++) {

                // if we fins matching char after current loop until next one doesnt match
                // incrementing char match so the compression has correct amount in it
                if (row[i + 1] ==  row[i]) {
                    
                    for (int j = 1; row[i + j] == row[i]; j++) {
                        char_match += 1;
                        
                    }
                }

                // allocating memory depending if malloc was done or not
                if (malloc_flag == 0) {
                    *compressed_file = (unsigned char *)malloc(sizeof(char) * 5);
                    if (*compressed_file == NULL) {
                        fprintf(stderr, "malloc failed\n");
                        exit(1);
                    }
                    malloc_flag = 1;
                } else {
                    *compressed_file = realloc(*compressed_file, current_position + 5);
                    if (*compressed_file == NULL) {
                        fprintf(stderr, "malloc failed\n");
                        exit(1);
                    }
                }

                /* adding the amount of the same character found to the array in 4 byte binary 
                by shifting the amount found by bitstatus that increments by 8 every loop 0-8-16-24 to get the only 8 bit binary*/
                for (int pos = 0; pos < 4; pos++) {
                    (*compressed_file)[current_position + pos] = (char_match >> bitstatus) & 0xFF;
                    bitstatus += 8;
                    
                }
                // incrementing position and adding the single character
                current_position += 4;
                (*compressed_file)[current_position] = row[i];
                // if char_match is greater than 1 we up the loop i so we dont encounter already seen chars
                last_found_char = row[i];
                if (char_match > 1) {
                    i += char_match - 1;
                }
                // returning char_match to one
                // adding one to the current position so we stay in sync
                //bitstatus back to 0 so compression works on bitshift

                last_char_match = char_match;
                char_match = 1;
                current_position += 1;
                bitstatus = 0;
                
            }

        }
    free(row);
    return current_position;
}

// opening files and returing handle
FILE* file_handler(const char *file) {

    FILE *handle;
    handle = fopen(file, "r");

    if (handle == NULL) {
        fprintf(stderr, "my-zip: cannot open file\n");
        exit(1);
    }
    return handle;
}


/* main taked in one or more files to compress it loops through the given files and compresses them 
   using rle*/
int main(int argc, char*argv[]) {
    FILE *rhandle;
    int current_argument = 1;
    unsigned char *compressed_file = NULL;
    long int current_position;


    if (argc > 1) {
            while (argv[current_argument] != NULL) {

                rhandle = file_handler(argv[current_argument]);
                current_position = file_compressor(rhandle, &compressed_file);
                fclose(rhandle);
                current_argument += 1;
            }
        }else {
                fprintf(stderr, "my-zip: file1 [file2 ...]\n");
                exit(1);
            }
    // adding '\0' to the end of the array before printing then freeing the memory
    compressed_file = realloc(compressed_file, current_position + 1);
    if (compressed_file == NULL) {
        fprintf(stderr, "realloc failed\n");
        exit(1);
    }
    compressed_file[current_position] = '\0';
    fwrite(compressed_file, 1, current_position, stdout);
    free(compressed_file);

    return 0;
}
