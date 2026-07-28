#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#include "omp_line_buffer.h"

#define SIZE 10       
#define MAXLINE HPC_LINE_MAX

hpc_line_buffer_t buffer;
int finished_producers = 0;
const char *search_word = "important"; 

int main() {
    int producers = 2;
    int consumers = 2;
    hpc_line_buffer_init(&buffer, SIZE);
    #pragma omp parallel num_threads(producers + consumers)
    {
        int id = omp_get_thread_num();
        if (id < producers) {
            char fname[20];
            sprintf(fname, "file%d.txt", id + 1);
            FILE *fp = fopen(fname, "r");
            if (fp != NULL) {
                char line[MAXLINE];
                while (fgets(line, MAXLINE, fp)) {
                    hpc_line_buffer_push(&buffer, line);
                }
                fclose(fp);
            }
            
            #pragma omp atomic
            finished_producers++;
        }
        else {
            while (1) {
                char line[MAXLINE] = "";

                if (hpc_line_buffer_try_pop(&buffer, line)) {
                    if (strstr(line, search_word) != NULL) {
                        #pragma omp critical
                        {
                            printf("Consumer %d found match: %s", id, line);
                        }
                    }
                } else {
                    if (finished_producers >= producers) break;
                }
            }
        }
    }

    hpc_line_buffer_destroy(&buffer);
    return 0;
}
