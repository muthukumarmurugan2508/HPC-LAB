#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#include "hpc_utils.h"
#include "ring_buffer.h"
#include "str_utils.h"

#define BUFFER_SIZE 5
#define TOTAL_STRINGS 20
#define MAX_STR_LEN 15

// Task structure
typedef struct {
    char data[MAX_STR_LEN + 1];
    int task_type; 
} StringTask;

hpc_ring_t work_buffer;
pthread_mutex_t file_mutex;
FILE *fp;

void *server(void *arg) {
    for (int i = 0; i < TOTAL_STRINGS; i++) {
        StringTask t;
        hpc_random_string(t.data, 5, 9);
        t.task_type = rand() % 3;

        hpc_ring_push(&work_buffer, &t);
        printf("[Server] Produced: %s (Type: %d)\n", t.data, t.task_type);
    }
    pthread_exit(NULL);
}

void *worker(void *arg) {
    int thread_id = *(int*)arg;

    while (1) {
        StringTask t;
        hpc_ring_pop(&work_buffer, &t);

        char result[200];
        if (t.task_type == 0) {
            char rev[MAX_STR_LEN + 1];
            hpc_reverse_string(t.data, rev);
            sprintf(result, "Thread %d [REVERSE]: %s -> %s\n", thread_id, t.data, rev);
        }
        else if (t.task_type == 1) {
            sprintf(result, "Thread %d [PALINDROME]: %s -> %s\n", thread_id, t.data,
                    hpc_is_palindrome(t.data) ? "YES" : "NO");
        }
        else {
            sprintf(result, "Thread %d [FREQ of 'a']: %s -> %d\n", thread_id, t.data,
                    hpc_count_char(t.data, 'a'));
        }

        // Print and Save to file
        printf("%s", result);
        pthread_mutex_lock(&file_mutex);
        fprintf(fp, "%s", result);
        pthread_mutex_unlock(&file_mutex);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t server_thread, w1, w2, w3;
    int id1 = 1, id2 = 2, id3 = 3;
    srand(time(NULL));
    fp = hpc_xfopen("result.txt", "w");
    hpc_ring_init(&work_buffer, BUFFER_SIZE, sizeof(StringTask));
    pthread_mutex_init(&file_mutex, NULL);
    pthread_create(&server_thread, NULL, server, NULL);
    pthread_create(&w1, NULL, worker, &id1);
    pthread_create(&w2, NULL, worker, &id2);
    pthread_create(&w3, NULL, worker, &id3);
    pthread_join(server_thread, NULL);
    pthread_join(w1, NULL);
    pthread_join(w2, NULL);
    pthread_join(w3, NULL);
    fclose(fp);
    hpc_ring_destroy(&work_buffer);
    pthread_mutex_destroy(&file_mutex);

    printf("\nAll strings processed. Check result.txt\n");
    return 0;
}
