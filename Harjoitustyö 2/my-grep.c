#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// find row function takes in keyword to find from the given input and outputs the row its found on
void find_row(FILE *input, const char* keyword) {

    char *row = NULL;
    size_t row_len = 0;
    long int char_amount;
    long int keyword_pos = 0;
    char *match_row;
    int match_flag = 0;
    int keyword_len = strlen(keyword);
    int current_row_match;

    // main loop that reads a row and checks it through for the keyword
    while((char_amount = getline(&row, &row_len, input)) != -1) {

      // allocating memory for a row
        match_row = (char*)malloc(sizeof(char) * char_amount + 1);
        if (match_row == NULL) {
            fprintf(stderr, "malloc failed");
            exit(1);
        }
        // setting keyword position and current match to 0 and adding '\0' to the and of array
        match_row[char_amount] = '\0';
        keyword_pos = 0;
        current_row_match = 0;
        
        /* outer for loop goes throught the whole row char by char 
           if matching first char is found inner loop goes until no match or a match is found*/
        for (int i = 0; i < char_amount; i++) {

            if (row[i] == keyword[keyword_pos] && current_row_match == 0) {

                for (int j = 0; j < keyword_len; j++) {

                    if ((i + j) >= char_amount || row[i+j] != keyword[keyword_pos]) {
                        keyword_pos = 0;
                        match_flag = 0;
                        current_row_match = 0;
                        break;
                    }
                    // incrementing keyword position and continuing to loop
                    keyword_pos += 1;
                    match_flag = 1;
                    current_row_match = 1;
                }
                keyword_pos = 0;
            }
            match_row[i] = row[i];
            
        }
      // printing out found match row if match_flag is 1, else free the match_row and continue 
        if (match_flag == 1) {
            fprintf(stdout, "%s", match_row);
            free(match_row);
            match_flag = 0;
        } else {
            free(match_row);
        }
    }
    free(row);
}

// opening given files
FILE* file_handler(const char *file) {

    FILE *handle;

    handle = fopen(file, "r");

    if (handle == NULL) {
        fprintf(stderr, "my-grep: cannot open file\n");
        exit(1);
    }

    return handle;
}

// program takes in search term and one or more files to search
int main(int argc, char *argv[]) {
    FILE *handle;
    int current_argument = 2;

    if (argc > 1) {
        
        // reading from stdin and finding given searchterm
        if (argc == 2) {
            find_row(stdin, argv[1]);
        }
        
        // reading file and searching searchterm
        if (argc > 2) {
            while (argv[current_argument] != NULL) {
                handle = file_handler(argv[current_argument]);
                find_row(handle, argv[1]);
                fclose(handle);
                current_argument += 1;
            }

        }
    } else {
        fprintf(stderr, "my-grep: searchterm [file ...]\n");
        exit(1);

    }
    return 0;
}
