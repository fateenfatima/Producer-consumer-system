#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include "method_headers.h"

#define BUFFER_SIZE 5   // small buffer size for demo
#define OPS 10          // number of produce/consume steps per thread

// Shared buffer and index
static int buffer[BUFFER_SIZE];
static int count = 0;  // number of items in buffer (unsafe)

// Producer thread (unsafe)
void* producer2(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < OPS; i++) {
        if (count < BUFFER_SIZE) {  // check buffer space
            buffer[count] = i + 1;  // produce item
            count++;
            printf("[P%d] produced -> buffer count = %d\n", id, count);
        } else {
            printf("[P%d] buffer full! could not produce\n", id);
        }

        usleep(100000);  // 0.1s delay to see steps
    }

    return NULL;
}

// Consumer thread (unsafe)
void* consumer2(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < OPS; i++) {
        if (count > 0) {  // check if buffer has items
            int item = buffer[count - 1];  // consume last item
            count--;
            printf("    [C%d] consumed -> buffer count = %d\n", id, count);
        } else {
            printf("    [C%d] buffer empty! could not consume\n", id);
        }

        usleep(150000);  // 0.15s delay
    }

    return NULL;
}

void method2() {
    int p, c;

    printf("\nEnter number of producer threads: ");
    scanf("%d", &p);

    printf("Enter number of consumer threads: ");
    scanf("%d", &c);

    pthread_t producers[p];
    pthread_t consumers[c];

    int idsP[p];
    int idsC[c];

    printf("\nCreating %d producer(s) and %d consumer(s)...\n\n", p, c);

    // Create producers
    for (int i = 0; i < p; i++) {
        idsP[i] = i + 1;
        pthread_create(&producers[i], NULL, producer2, &idsP[i]);
    }

    // Create consumers
    for (int i = 0; i < c; i++) {
        idsC[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer2, &idsC[i]);
    }

    // Join producers
    for (int i = 0; i < p; i++) {
        pthread_join(producers[i], NULL);
    }

    // Join consumers
    for (int i = 0; i < c; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Final summary
    printf("\n===================================\n");
    printf(" FINAL BUFFER COUNT = %d\n", count);
    printf(" (Expected depends on thread interleaving so, race conditions possible!)\n");
    printf("===================================\n\n");

    // Reset buffer
    count = 0;
}