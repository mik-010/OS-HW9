#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 6
int arr[SIZE] = {1, 2, 3, 4, 5, 6};

typedef struct {
    int start;
    int end;
} Range;

void* partial_sum(void* arg) {
    Range* r = (Range*)arg;
    int sum = 0;
    for (int i = r->start; i < r->end; i++)
        sum += arr[i];
    printf("Sum from indecies %d to %d = %d\n", r->start, r->end - 1, sum);
    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2;
    Range r1 = {0, SIZE / 2};
    Range r2 = {SIZE / 2, SIZE};

    pthread_create(&t1, NULL, partial_sum, &r1);
    pthread_create(&t2, NULL, partial_sum, &r2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}

