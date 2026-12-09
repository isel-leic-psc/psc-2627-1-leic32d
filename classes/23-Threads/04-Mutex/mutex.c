#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <pthread.h>

uint64_t counter = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *increment(void *arg)
{
    uint64_t count = (uintptr_t)arg;

    for (uint64_t i = 0; i < count; ++i) {
        pthread_mutex_lock(&mutex);
        counter++;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[4];
    uint64_t counts[] = {1000000, 2000000, 3000000, 4000000};
    uint64_t expected = 0;

    for (int i = 0; i < 4; ++i) {
        expected += counts[i];
        pthread_create(&threads[i], NULL,
                       increment, (void *)(uintptr_t)counts[i]);
    }

    for (int i = 0; i < 4; ++i)
        pthread_join(threads[i], NULL);

    printf("Expected: %" PRIu64 "\n", expected);
    printf("Actual:   %" PRIu64 "\n", counter);
    printf("%s\n", counter == expected ? "OK" : "FAIL");

    pthread_mutex_destroy(&mutex);

    return 0;
}
