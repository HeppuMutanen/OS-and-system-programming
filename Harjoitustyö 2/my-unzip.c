#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/* decompressor takes in a compressed file handle and decompresses it*/
void file_decompressor(FILE *handle) {

    // initializing variables
    char temp_buffer[5];
    uint32_t amount_of_chars = 0;
    uint32_t temp_calculation = 0;
    char current_char;
    unsigned char *printf_buf;
    int bitstatus = 24;

    // reading 5 bytes into temp_buffer and decompressing it using bitwise operators
    // shifting bits to correct position and combining into 32 bit int
    while (fread(temp_buffer, sizeof(char), 5, handle) == 5) {
        current_char = temp_buffer[4];
        for (int i = 3; i > -1; i--) {
            temp_calculation = (temp_buffer[i] << bitstatus);
            amount_of_chars |= temp_calculation;
            bitstatus -= 8;
        }

        printf_buf = (unsigned char *)malloc(sizeof(char) * (amount_of_chars + 1));
        printf_buf[amount_of_chars] = '\0';

        if (printf_buf == NULL) {
            fprintf(stderr, "malloc failed");
            exit(1);
        }
        for (int j = 0; j < amount_of_chars; j++) {
            printf_buf[j] = current_char;
        }
        printf("%s", printf_buf);
        amount_of_chars = 0;
        bitstatus = 24;
        free(printf_buf);
    }
}

// openinig files and returning handle
FILE* file_handler(const char *file) {

    FILE *handle;
    handle = fopen(file, "r");

    if (handle == NULL) {
        fprintf(stderr, "my-unzip: cannot open file\n");
        exit(1);
    }
    return handle;
}

// main takes in or more files and unzips them
int main(int argc, char *argv[]) {
    FILE *rhandle;
    int current_argument = 1;


    if (argc > 1) {
            while (argv[current_argument] != NULL) {

                rhandle = file_handler(argv[current_argument]);
                file_decompressor(rhandle);
                fclose(rhandle);
                current_argument += 1;
            }
        }else {
                fprintf(stdout, "my-unzip: file1 [file2 ...]\n");
                exit(1);
            }
    return 0;
}
