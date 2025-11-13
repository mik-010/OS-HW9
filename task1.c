#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* run(void* arg) {
    long id = (long)arg;
    printf("Thread %ld is running\n", id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];
    for (long i = 0; i < 3; i++) {
        if (pthread_create(&threads[i], NULL, run, (void*)i) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], NULL);

    printf("All threads completed.\n");
    return 0;
}

