#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 5
int numbers[SIZE] = {1, 2, 3, 4, 5};

void* square(void* arg) {
    int n = *(int*)arg;
    printf("%d square is %d\n", n, n * n);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[SIZE];

    for (int i = 0; i < SIZE; i++)
        pthread_create(&threads[i], NULL, square, &numbers[i]);

    for (int i = 0; i < SIZE; i++)
        pthread_join(threads[i], NULL);

    return 0;
}

