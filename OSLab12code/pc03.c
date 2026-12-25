/* pc03.c 一组生产者、一组消费者，公用 n 个环形缓冲区 */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define BUF_SIZE 10
#define PRODUCER_NUM 3
#define CONSUMER_NUM 2
#define PRODUCE_COUNT 6  // 3 * 6 = 18
#define CONSUME_COUNT 9  // 2 * 9 = 18

sem_t empty;
sem_t full;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

int Bank[BUF_SIZE] = {0};
int in = 0, out = 0;

void printBank(void) {
    printf("Bank:");
    for (int i = 0; i < BUF_SIZE; i++) {
        printf("[%d]", Bank[i]);
        if (i == BUF_SIZE - 1) putchar('\n');
    }
}

void *producerThd(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < PRODUCE_COUNT; i++) {
        sem_wait(&empty);
        pthread_mutex_lock(&lock);

        int pos = in;
        Bank[in] = 1;
        in = (in + 1) % BUF_SIZE;
        printf("[生产者 %d] 放入缓冲区 %d | ", id, pos);
        printBank();

        pthread_mutex_unlock(&lock);
        sem_post(&full);

        usleep(150000);
    }
    pthread_exit(0);
}

void *consumerThd(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < CONSUME_COUNT; i++) {
        sem_wait(&full);
        pthread_mutex_lock(&lock);

        int pos = out;
        Bank[out] = 0;
        out = (out + 1) % BUF_SIZE;
        printf("[消费者 %d] 取出缓冲区 %d | ", id, pos);
        printBank();

        pthread_mutex_unlock(&lock);
        sem_post(&empty);

        usleep(300000);
    }
    pthread_exit(0);
}

int main(void) {
    pthread_t producers[PRODUCER_NUM], consumers[CONSUMER_NUM];
    int prod_ids[PRODUCER_NUM], cons_ids[CONSUMER_NUM];

    sem_init(&empty, 0, BUF_SIZE);
    sem_init(&full, 0, 0);

    for (int i = 0; i < PRODUCER_NUM; i++) {
        prod_ids[i] = i + 1;
        pthread_create(&producers[i], NULL, producerThd, &prod_ids[i]);
    }
    for (int i = 0; i < CONSUMER_NUM; i++) {
        cons_ids[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumerThd, &cons_ids[i]);
    }

    for (int i = 0; i < PRODUCER_NUM; i++) {
        pthread_join(producers[i], NULL);
    }
    for (int i = 0; i < CONSUMER_NUM; i++) {
        pthread_join(consumers[i], NULL);
    }

    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&lock);
    return 0;
}
