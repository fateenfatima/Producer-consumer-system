#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include "method_headers.h"

#define BUFFER_SIZE 5

// ===== Static globals =====
static int buffer[BUFFER_SIZE];
static int count = 0;                 // Number of items in buffer
static pthread_mutex_t mutex;          // Mutex for buffer
static pthread_cond_t not_full;        // Condition: buffer not full
static pthread_cond_t not_empty;       // Condition: buffer not empty

// ===== Producer thread =====
void* producer7(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < 5; i++) {
        int item = rand() % 100;

        pthread_mutex_lock(&mutex);

        // Wait while buffer full
        while (count == BUFFER_SIZE) {
            printf("[P%d] waiting, buffer full...\n", id);
            pthread_cond_wait(&not_full, &mutex);
        }

        // Produce item
        buffer[count] = item;
        count++;
        printf("[P%d] produced %d -> buffer: [", id, item);
        for (int j = 0; j < count; j++) printf("%d ", buffer[j]);
        printf("]\n");

        pthread_cond_signal(&not_empty);   // signal consumer
        printf("[P%d] signaled not_empty\n", id);

        pthread_mutex_unlock(&mutex);

        printf("[P%d] unlocked buffer\n", id);
        usleep(200000);  // delay for readability
    }

    printf("[P%d] finished producing.\n", id);
    return NULL;
}

// ===== Consumer thread =====
void* consumer7(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&mutex);

        // Wait while buffer empty
        while (count == 0) {
            printf("    [C%d] waiting, buffer empty...\n", id);
            pthread_cond_wait(&not_empty, &mutex);
        }

        // Consume item
        int item = buffer[count - 1];
        count--;
        printf("    [C%d] consumed %d -> buffer: [", id, item);
        for (int j = 0; j < count; j++) printf("%d ", buffer[j]);
        printf("]\n");

        pthread_cond_signal(&not_full);    // signal producer
        printf("    [C%d] signaled not_full\n", id);

        pthread_mutex_unlock(&mutex);

        printf("    [C%d] unlocked buffer\n", id);
        usleep(250000); // delay
    }

    printf("    [C%d] finished consuming.\n", id);
    return NULL;
}

// ===== Method 7 function =====
void method7() {
    int p, c;

    printf("\nEnter number of producer threads: ");
    scanf("%d", &p);
    printf("Enter number of consumer threads: ");
    scanf("%d", &c);

    pthread_t producers[p], consumers[c];
    int idsP[p], idsC[c];

    // Initialize mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);

    printf("\nStarting %d producer(s) and %d consumer(s)...\n\n", p, c);

    // Create producer threads
    for (int i = 0; i < p; i++) {
        idsP[i] = i + 1;
        pthread_create(&producers[i], NULL, producer7, &idsP[i]);
    }

    // Create consumer threads
    for (int i = 0; i < c; i++) {
        idsC[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer7, &idsC[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < p; i++) pthread_join(producers[i], NULL);
    for (int i = 0; i < c; i++) pthread_join(consumers[i], NULL);

    printf("\nMethod 7 finished. Final buffer count = %d\n", count);

    // Destroy mutex and condition variables
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);
}