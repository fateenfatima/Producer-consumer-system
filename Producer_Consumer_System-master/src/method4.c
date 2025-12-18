#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include "method_headers.h"

#define BUFFER_SIZE 5

// ===== Static globals =====
static int buffer[BUFFER_SIZE];
static int count = 0;          // Number of items in buffer
static pthread_mutex_t mutex;   // Mutex for buffer
static sem_t empty;             // Counting semaphore for empty slots
static sem_t full;              // Counting semaphore for full slots

// ===== Producer thread =====
void* producer4(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < 5; i++) {   // Each producer produces 5 items
        int item = rand() % 100;

        printf("[P%d] waiting for empty slot...\n", id);
        sem_wait(&empty);           // wait (decrease empty)
        printf("[P%d] got empty slot\n", id);

        pthread_mutex_lock(&mutex); // lock buffer
        printf("[P%d] locked buffer\n", id);

        buffer[count] = item;
        count++;
        printf("[P%d] produced %d -> buffer: [", id, item);
        for (int j = 0; j < count; j++) printf("%d ", buffer[j]);
        printf("]\n");

        pthread_mutex_unlock(&mutex); // unlock buffer
        printf("[P%d] unlocked buffer\n", id);

        sem_post(&full);             // signal full
        printf("[P%d] signaled full\n", id);

        usleep(200000);              // small delay for readability
    }
    printf("[P%d] finished producing.\n", id);
    return NULL;
}

// ===== Consumer thread =====
void* consumer4(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < 5; i++) {   // Each consumer consumes 5 items
        printf("    [C%d] waiting for full slot...\n", id);
        sem_wait(&full);            // wait (decrease full)
        printf("    [C%d] got full slot\n", id);

        pthread_mutex_lock(&mutex); // lock buffer
        printf("    [C%d] locked buffer\n", id);

        int item = buffer[count - 1];
        count--;
        printf("    [C%d] consumed %d -> buffer: [", id, item);
        for (int j = 0; j < count; j++) printf("%d ", buffer[j]);
        printf("]\n");

        pthread_mutex_unlock(&mutex); // unlock buffer
        printf("    [C%d] unlocked buffer\n", id);

        sem_post(&empty);           // signal empty
        printf("    [C%d] signaled empty\n", id);

        usleep(250000);             // small delay
    }
    printf("    [C%d] finished consuming.\n", id);
    return NULL;
}

// ===== Method 4 function =====
void method4() {
    int p, c;

    printf("\nEnter number of producer threads: ");
    scanf("%d", &p);
    printf("Enter number of consumer threads: ");
    scanf("%d", &c);

    pthread_t producers[p], consumers[c];
    int idsP[p], idsC[c];

    // Initialize mutex and semaphores
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE); // initially buffer empty
    sem_init(&full, 0, 0);            // initially nothing full

    printf("\nStarting %d producer(s) and %d consumer(s)...\n\n", p, c);

    // Create producer threads
    for (int i = 0; i < p; i++) {
        idsP[i] = i + 1;
        pthread_create(&producers[i], NULL, producer4, &idsP[i]);
    }

    // Create consumer threads
    for (int i = 0; i < c; i++) {
        idsC[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer4, &idsC[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < p; i++) pthread_join(producers[i], NULL);
    for (int i = 0; i < c; i++) pthread_join(consumers[i], NULL);

    printf("\nMethod 4 finished. Final buffer count = %d\n", count);

    // Destroy mutex and semaphores
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);
}