#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include "method_headers.h"

#define BUFFER_SIZE 5

// ===== Static globals =====
static int buffer[BUFFER_SIZE];
static int count = 0;
static int binary = 1;           // binary semaphore
static sem_t empty;              // Counting semaphore for empty slots
static sem_t full;               // Counting semaphore for full slots

// ===== Producer thread =====
void* producer6(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < 5; i++) {
        int item = rand() % 100;

        printf("[P%d] waiting for empty slot...\n", id);
        sem_wait(&empty);
        printf("[P%d] acquired empty slot\n", id);

        // ----- HARD-CODED BINARY SEMAPHORE -----
        while (binary == 0) usleep(1000); // wait
        binary = 0;                       // lock
        printf("[P%d] entered critical section\n", id);

        buffer[count] = item;
        count++;
        printf("[P%d] produced %d -> buffer: [", id, item);
        for (int j = 0; j < count; j++) printf("%d ", buffer[j]);
        printf("]\n");

        binary = 1;   // unlock
        printf("[P%d] exited critical section\n", id);

        sem_post(&full);
        printf("[P%d] signaled full\n", id);

        usleep(200000);
    }

    printf("[P%d] finished producing.\n", id);
    return NULL;
}

// ===== Consumer thread =====
void* consumer6(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < 5; i++) {
        printf("    [C%d] waiting for full slot...\n", id);
        sem_wait(&full);
        printf("    [C%d] acquired full slot\n", id);

        // ----- HARD-CODED BINARY SEMAPHORE -----
        while (binary == 0) usleep(1000); // wait
        binary = 0;                       // lock
        printf("    [C%d] entered critical section\n", id);

        int item = buffer[count - 1];
        count--;
        printf("    [C%d] consumed %d -> buffer: [", id, item);
        for (int j = 0; j < count; j++) printf("%d ", buffer[j]);
        printf("]\n");

        binary = 1;   // unlock
        printf("    [C%d] exited critical section\n", id);

        sem_post(&empty);
        printf("    [C%d] signaled empty\n", id);

        usleep(250000);
    }

    printf("    [C%d] finished consuming.\n", id);
    return NULL;
}

// ===== Method 6 function =====
void method6() {
    int p, c;

    printf("\nEnter number of producer threads: ");
    scanf("%d", &p);
    printf("Enter number of consumer threads: ");
    scanf("%d", &c);

    pthread_t producers[p], consumers[c];
    int idsP[p], idsC[c];

    // Initialize semaphores
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    printf("\nStarting %d producer(s) and %d consumer(s)...\n\n", p, c);

    for (int i = 0; i < p; i++) {
        idsP[i] = i + 1;
        pthread_create(&producers[i], NULL, producer6, &idsP[i]);
    }

    for (int i = 0; i < c; i++) {
        idsC[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer6, &idsC[i]);
    }

    for (int i = 0; i < p; i++) pthread_join(producers[i], NULL);
    for (int i = 0; i < c; i++) pthread_join(consumers[i], NULL);

    printf("\nMethod 6 finished. Final buffer count = %d\n", count);

    sem_destroy(&empty);
    sem_destroy(&full);
}
