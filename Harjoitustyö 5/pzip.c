#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/sysinfo.h>
#include <pthread.h>
#include <string.h>


// struct for every thread that has the info they need
typedef struct {
    unsigned char *input;
    int input_start;
    int input_end;

    unsigned char *output;
    size_t output_size;

} THREAD_INFO;


// file compressor is the function threads run in parallel to compress their own part of the file
void *file_compressor(void *arg) {
    int malloc_flag = 0;
    uint32_t char_match = 1;
    int bitstatus = 0;

    THREAD_INFO *threads = arg;

    long int current_pos = 0;


    for (int i = threads->input_start; i < threads->input_end; i++) {

        if (i + 1 < threads->input_end && threads->input[i + 1] ==  threads->input[i]) {
                    
            for (int j = 1; i + j < threads->input_end && threads->input[i + j] == threads->input[i]; j++) {
                char_match += 1;
                        
            }
        }
        
        if (malloc_flag == 0) {
            threads->output = (unsigned char *)malloc(sizeof(char) * 5);
            if (threads->output == NULL) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }
            malloc_flag = 1;
        } else {
            threads->output = realloc(threads->output, current_pos + 5);
            if (threads->output == NULL) {
                fprintf(stderr, "realloc failed\n");
                exit(1);
            }
        }


        for (int pos = 0; pos < 4; pos++) {
            threads->output[current_pos + pos] = (char_match >> bitstatus) & 0xFF;
            bitstatus += 8;
        }

        threads->output[current_pos + 4] = threads->input[i];
        

        current_pos += 5;
        i += char_match - 1;

        char_match = 1;

        bitstatus = 0;
    }
    
    threads->output_size = current_pos;threads->output_size = current_pos;

    return NULL;
}


long int file_collector(FILE *handle, unsigned char **complete_file) {

    size_t file_size;
    static size_t all_file_size = 0;

    fseek(handle, 0, SEEK_END);
    file_size = ftell(handle);
    //all_file_size += file_size;
    fseek(handle, 0, SEEK_SET);

    *complete_file = realloc(*complete_file, all_file_size + file_size);

    if (fread(*complete_file + all_file_size, sizeof(char), file_size, handle) != file_size) {
        fprintf(stderr, "Failed to read from the file\n");
        exit(1);
    }
    all_file_size += file_size;
    return all_file_size;
}

void file_splitter(unsigned char **complete_file, size_t all_file_size, THREAD_INFO *threads, int processors) {
    int overflow;
    long int splitted_size;
    long int packet_size;
    long int input_start_position = 0;
    long int input_end_position = 0;

    overflow = all_file_size % processors;
    splitted_size = all_file_size / processors;
    

    for (int i = 0; i < processors; i++) {

        if (i < overflow) {
            packet_size = splitted_size + 1;
        } else {
            packet_size = splitted_size;
        }
        input_end_position += packet_size;

        threads[i].input = *complete_file;
        threads[i].input_start = input_start_position;
        threads[i].input_end = input_end_position;

        input_start_position += packet_size;
    }

}

void thread_maker(int count, THREAD_INFO *threads) {
    pthread_t *thread_id;

    thread_id = malloc(sizeof(pthread_t) * count);

    for (int i = 0; i < count; i++) {
        pthread_create(&thread_id[i], NULL, file_compressor, &threads[i]);
    }
    for (int i = 0; i < count; i++) {
        pthread_join(thread_id[i], NULL);
    }
    free (thread_id);
}

void combiner(THREAD_INFO *threads, int processors) {

    unsigned char *results = NULL;
    uint32_t temp_calc_1 = 0;
    uint32_t temp_calc_2 = 0;
    uint32_t temp_result_1 = 0;
    uint32_t temp_result_2 = 0;
    uint32_t total_result = 0;
    int bitstatus = 24;
    long int current_size = 0;

    results = malloc(threads[0].output_size);
    if (results == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    memcpy(results, threads[0].output, threads[0].output_size);

    current_size = threads[0].output_size;

    for (int i = 1; i < processors; i++) {


        if (results[current_size - 1] == threads[i].output[4]) {


            for (int j = 3; j >= 0; j--) {
                temp_calc_1 = ((uint32_t)results[current_size - 5 + j]) << bitstatus;
                temp_result_1 |= temp_calc_1;

                temp_calc_2 = ((uint32_t)threads[i].output[j]) << bitstatus;
                temp_result_2 |= temp_calc_2;

                bitstatus -= 8;
                }
            
            total_result = temp_result_1 + temp_result_2;
            temp_calc_1 = 0;
            temp_calc_2 = 0;
            temp_result_1 = 0;
            temp_result_2 = 0;
            bitstatus = 0;

            for (int pos = 0; pos < 4; pos++) {
                results[current_size - 5 + pos] = (total_result >> bitstatus) & 0xFF;
                bitstatus += 8;
            }
            bitstatus = 24;

            results = realloc(results, current_size + threads[i].output_size - 5);
            if (results == NULL) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }
            

            memcpy(results + current_size, threads[i].output + 5, threads[i].output_size - 5);
            current_size += threads[i].output_size - 5;

            
        } else {
            results = realloc(results, current_size + threads[i].output_size);
            if (results == NULL) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }
            memcpy(results + current_size, threads[i].output, threads[i].output_size);
            current_size += threads[i].output_size;
            
        }
    }

    fwrite(results, 1, current_size, stdout);
    free(results);
}



FILE* file_handler(const char *file) {

    FILE *handle;
    handle = fopen(file, "r");

    if (handle == NULL) {
        fprintf(stderr, "pzip: cannot open file\n");
        exit(1);
    }
    return handle;
}



int main(int argc, char*argv[]) {
    FILE *rhandle;
    int current_argument = 1;
    unsigned char *complete_file = NULL;
    THREAD_INFO *threads;
    size_t all_file_size = 0;

    if (argc > 1) {
            while (argv[current_argument] != NULL) {

                rhandle = file_handler(argv[current_argument]);
                all_file_size = file_collector(rhandle, &complete_file);
                fclose(rhandle);
                current_argument += 1;
            }

            int processors = get_nprocs();
            if (all_file_size < (size_t)processors) {
                processors = all_file_size;
            }
            threads = calloc(processors, sizeof(THREAD_INFO));
            if (threads == NULL) {
                fprintf(stderr, "calloc failed\n");
                exit(1);
            }
            file_splitter(&complete_file, all_file_size, threads, processors);
            thread_maker(processors, threads);
            combiner(threads, processors);


    }else {
        fprintf(stderr, "pzip: file1 [file2 ...]\n");
        exit(1);
    }
    

    free(threads);

    return 0;
}
