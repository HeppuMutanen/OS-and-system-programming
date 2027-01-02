#include <stdio.h>
#include <stdlib.h>

// traverse and print function take one file at the time and prtins to stdout
void traverse_and_print(FILE *input) {
    ssize_t char_amount;
    char *row = NULL;
    size_t row_len = 0;
    long int current_position = 0;

    long file_size;

    // seeking to the end of the given file to find out its length
    // using the length to give char array its correct size
    fseek(input, 0, SEEK_END);
    file_size = ftell(input);
    fseek(input, 0, SEEK_SET);

    char *file_contents = malloc(file_size + 1);
    if (file_contents == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    //adding null terminator to the end of the array
    file_contents[file_size] = '\0';

    //looping throught the lines of the file and individual characters to add to the array
    while((char_amount = getline(&row, &row_len, input)) != -1) {
        

        for (int i = 0; i < char_amount; i++) {
            file_contents[current_position] = row[i];
            current_position += 1;
        }

    }
    fprintf(stdout, "%s", file_contents);

    //freeing the row that getline mallocs
    free(file_contents);
    free(row);

}

// opening and cheking file status
FILE* file_opener(const char *file) {
    FILE *handle;

    handle = fopen(file, "r");

    if (handle == NULL) {
        fprintf(stderr, "my-cat: cannot open file\n");
        exit(1);
    }
    return handle;
}

/* main function takes in one or more files and prints them out in loop 
   if no files are given or the program run was succesfull returns 0*/
int main(int argc, char *argv[]) {
    FILE *handle;
    int current_argument = 1;


    if (argc >= 2) {
        while (argv[current_argument] != NULL) {
            handle = file_opener(argv[current_argument]);
            traverse_and_print(handle);
            fclose(handle);
            current_argument += 1;
        }

    }
    return 0;
}
