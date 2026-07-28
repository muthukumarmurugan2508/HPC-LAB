#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#include "src/text_filter.h"

LineBuffer buffer;
int finished_producers = 0;
const char *search_word = "important";
omp_lock_t lock;

int main() {
    int producers = 2;
    int consumers = 2;
    line_buffer_init(&buffer);
    omp_init_lock(&lock);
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
                    int inserted = 0;
                    while (!inserted) {
                        omp_set_lock(&lock);
                        inserted = line_buffer_push(&buffer, line);
                        omp_unset_lock(&lock);
                    }
                }
                fclose(fp);
            }

            #pragma omp atomic
            finished_producers++;
        }
        else {
            while (1) {
                char line[MAXLINE] = "";
                int taken;

                omp_set_lock(&lock);
                taken = line_buffer_pop(&buffer, line);
                omp_unset_lock(&lock);

                if (taken) {
                    if (line_matches(line, search_word)) {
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

    omp_destroy_lock(&lock);
    return 0;
}
