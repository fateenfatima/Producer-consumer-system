#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5    // buffer size
#define OPS 5            // number of produce/consume operations per thread

static int buffer[BUFFER_SIZE]; // shared buffer
static int count = 0;           // number of items in buffer

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Utility function to print buffer state
void print_buffer() {
    printf("    Buffer: [");
    for (int i = 0; i < count; i++) {
        printf("%d", buffer[i]);
        if (i < count - 1) printf(", ");
    }
    printf("]\n");
}

// Producer thread
void* producer3(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < OPS; i++) {
        printf("[P%d] trying to lock mutex...\n", id);
        pthread_mutex_lock(&mutex);
        printf("[P%d] locked mutex.\n", id);

        // Produce item
        if (count < BUFFER_SIZE) {
            buffer[count] = i + 1;
            count++;
            printf("[P%d] produced item %d -> buffer count = %d\n", id, i + 1, count);
            print_buffer();
        } else {
            printf("[P%d] buffer full! cannot produce\n", id);
        }

        pthread_mutex_unlock(&mutex);
        printf("[P%d] unlocked mutex.\n", id);

        usleep(100000); // small delay
    }

    return NULL;
}

// Consumer thread
void* consumer3(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < OPS; i++) {
        printf("    [C%d] trying to lock mutex...\n", id);
        pthread_mutex_lock(&mutex);
        printf("    [C%d] locked mutex.\n", id);

        // Consume item
        if (count > 0) {
            int item = buffer[count - 1];
            count--;
            printf("    [C%d] consumed item %d -> buffer count = %d\n", id, item, count);
            print_buffer();
        } else {
            printf("    [C%d] buffer empty! cannot consume\n", id);
        }

        pthread_mutex_unlock(&mutex);
        printf("    [C%d] unlocked mutex.\n", id);

        usleep(150000); // small delay
    }

    return NULL;
}

void method3() {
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
        pthread_create(&producers[i], NULL, producer3, &idsP[i]);
    }

    // Create consumer threads
    for (int i = 0; i < c; i++) {
        idsC[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer3, &idsC[i]);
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
    printf(" FINAL BUFFER COUNT = %d\n", count);
    print_buffer();
    printf("===================================\n\n");

    // Reset buffer
    count = 0;
}