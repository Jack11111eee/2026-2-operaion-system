/* bookticket04.c 信号量模拟 4 个售票员线程卖 10 张票 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define THREAD_NUM 4
#define TOTAL_TICKETS 10

int ticket_no = 0; // 已售出票号，范围 1 ~ 10
sem_t mutex;

void *ticketAgent(void *arg) {
    pthread_t tid = pthread_self();
    printf("当前线程ID：%lu\n", (unsigned long)tid);
    usleep(10000); // 稍微停顿，便于 4 个线程都先打印完线程 ID

    while (1) {
        sem_wait(&mutex); // P 操作：加锁进入临界区

        if (ticket_no >= TOTAL_TICKETS) {
            sem_post(&mutex); // 退出前务必释放信号量，否则其他线程会死锁
            break;
        }
        ticket_no++;
        printf("%lu 卖第 %d 张票\n", (unsigned long)tid, ticket_no);

        sem_post(&mutex); // V 操作：解锁离开临界区
        usleep(10000);    // 模拟售票间隔，让 4 个线程交替参与卖票
    }

    pthread_exit(NULL);
}

int main(void) {
    pthread_t tids[THREAD_NUM];

    if (sem_init(&mutex, 0, 1) != 0) {
        perror("sem_init");
        return 1;
    }

    for (int i = 0; i < THREAD_NUM; i++) {
        if (pthread_create(&tids[i], NULL, ticketAgent, NULL) != 0) {
            perror("pthread_create");
            return 1;
        }
    }

    for (int i = 0; i < THREAD_NUM; i++) {
        pthread_join(tids[i], NULL);
    }

    sem_destroy(&mutex);
    return 0;
}
