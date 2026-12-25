/* pc01.c 一个生产者，一个消费者，公用一个缓冲区示例代码 */
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

sem_t empty;
sem_t full;

void *producerThd(void *arg) {
    for (int i = 0; i < 10; i++) {
        printf("**生产一个.**\n");
        sem_wait(&empty);
        printf("**放进商店.**\n");
        sem_post(&full);
    }
    pthread_exit(0);
}

void *consumerThd(void *arg) {
    for (int i = 0; i < 10; i++) {
        sem_wait(&full);
        printf("##买走一个.##\n");
        sem_post(&empty);
        printf("##消费一个.##\n");
    }
    pthread_exit(0);
}

int main(int argc, char *argv[]) {
    pthread_t producer_tid, consumer_tid;

    sem_init(&empty, 0, 1);
    sem_init(&full, 0, 0);

    pthread_create(&producer_tid, NULL, producerThd, NULL);
    pthread_create(&consumer_tid, NULL, consumerThd, NULL);

    pthread_join(producer_tid, NULL);
    pthread_join(consumer_tid, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    return 0;
}
