#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>

/* file_checker takes in files from the user and opens them for either reading or writing depending 
    on the order of the given files
    returns handle to the opened file*/
FILE* file_checker(const char *file, int input) {
    FILE *fhandle;
    if (input == 1 ) {
        fhandle = fopen(file, "r");
    } else {
        fhandle = fopen(file, "w");
    }
    
    if (fhandle == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", file);
        exit(1);
    }
    return fhandle;
}

/*user-input_reverser takes in the input and output place (input can be stdin or a file, output can be stdout or a file)*/
void user_input_reverser(FILE *input, FILE* output) {

  // initializing variables
    ssize_t char_amount;
    size_t row_len = 0;
    size_t total_chars = 0;
    char *row = NULL;
    char *revesed_string;
    int allocation_status = 0;

    size_t move_position;
    // main loop that runs until getline returns -1
    while ((char_amount = getline(&row, &row_len, input)) != -1) {
        // keeping track of total amount of chars
        total_chars += char_amount;
        // if the program hasnt done malloc yet it will do in and set the flag to 1
        if (allocation_status == 0) {
            
            move_position = total_chars;
            revesed_string = (char*)malloc(sizeof(char) * total_chars);
            
            if (revesed_string == NULL){
                fprintf(stderr, "malloc failed\n");
                exit(1);
            } else {
                // looping through the row and adding to revesed_string
                for (int i = 0; i < char_amount; i++) {
                    revesed_string[i] = row[i];
                }
            }
            allocation_status = 1;
        } else {
            // reallocating memory for next row and moving the elements in the array towards the end so new can be added to front
            revesed_string = realloc(revesed_string, total_chars);
            if (revesed_string == NULL){
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }
            memmove(revesed_string + (total_chars - move_position), revesed_string, move_position);
            move_position = total_chars;

            for (int i = 0; i < char_amount; i++) {
                revesed_string[i] = row[i];
            }
        }
        

    }
    /* adding nullterminator to the end by reallocatin memory 
      and placing to the end of reverse_string*/
    revesed_string = realloc(revesed_string, (total_chars + 1));
    if (revesed_string == NULL){
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    revesed_string[total_chars] = '\0';

    /*printing to the user specified place*/
    if (output == NULL) {
        fprintf(stdout, "%s", revesed_string);
    } else {
        fprintf(output, "%s", revesed_string);
    }
    
    free(revesed_string);
    free(row);

}

/*main function uses switch case to determine how the program should run, the user controls
  case 1: takes users input from the stdin
  case 2: takes in users given file and outputs to stdout
  case 3: takes in file from which to read and where to write the outputs
  this case also checks the files information so user cannot supply same file to read and write to.
  also handles too many arguments given to the program.
  on success returns 0*/
int main(int argc, char *argv[]) {
    FILE *rhandle;
    FILE *whandle;

    struct stat file_buf_1;
    struct stat file_buf_2;


    if (argc <= 3) {
        switch (argc) {

            case 1:
                user_input_reverser(stdin, NULL);
                break;
        
            case 2:
                if (argv[1] != NULL) {
                    rhandle = file_checker(argv[1], 1);
                    user_input_reverser(rhandle, NULL);
                    fclose(rhandle);
                }
                break;
        
            case 3:
                rhandle = file_checker(argv[1], 1);
                whandle = file_checker(argv[2], 2);

                // initializing stat structs for both files
                if (fstat(fileno(rhandle), &file_buf_1) != 0) {
                    exit(1);
                }
                if (fstat(fileno(whandle), &file_buf_2) != 0) {
                    exit(1);
                }

                // comparing the two opened files stat structs ino and dev numbers to see if the files are same or different
                if (file_buf_1.st_ino != file_buf_2.st_ino || file_buf_1.st_dev != file_buf_2.st_dev) {
                    user_input_reverser(rhandle, whandle);
                    fclose(rhandle);
                    fclose(whandle);
                } else {
                    fprintf(stderr, "Input and output file must differ\n");
                    exit(1);
                }
                break;
        }
    } else {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    return 0;
}
