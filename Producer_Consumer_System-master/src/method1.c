#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Shared counter (NO LOCK → unsafe)
static int counter = 0;

// Mutex for safe printing (optional, just to prevent mixed prints)
pthread_mutex_t print_lock = PTHREAD_MUTEX_INITIALIZER;

// Producer thread
void* producer(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < 10000; i++) {
        counter++; // unsafe increment

        // Print only every 1000 steps to reduce output
        if (i % 1000 == 0) {
            pthread_mutex_lock(&print_lock);
            printf("[P%d] produced, counter = %d\n", id, counter);
            pthread_mutex_unlock(&print_lock);
        }
    }
    return NULL;
}

// Consumer thread
void* consumer(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < 10000; i++) {
        counter--; // unsafe decrement

        // Print only every 1000 steps to reduce output
        if (i % 1000 == 0) {
            pthread_mutex_lock(&print_lock);
            printf("    [C%d] consumed, counter = %d\n", id, counter);
            pthread_mutex_unlock(&print_lock);
        }
    }
    return NULL;
}

void method1() {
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

    // Create producer threads
    for (int i = 0; i < p; i++) {
        idsP[i] = i + 1;
        pthread_create(&producers[i], NULL, producer, &idsP[i]);
    }

    // Create consumer threads
    for (int i = 0; i < c; i++) {
        idsC[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer, &idsC[i]);
    }

    // Wait for all producers
    for (int i = 0; i < p; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for all consumers
    for (int i = 0; i < c; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Final summary
    printf("\n===================================\n");
    printf(" FINAL COUNTER VALUE = %d\n", counter);
    printf(" (Expected = 0, but race conditions may occur!)\n");
    printf("===================================\n\n");

    // Reset counter
    counter = 0;
}