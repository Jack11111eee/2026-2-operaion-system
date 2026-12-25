/* bookticket02.c 使用互斥锁的订票系统 */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

int ticketAmout = 2; // 票的数量：全局变量
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *ticketAgent(void *arg) {
    // 上锁
    pthread_mutex_lock(&lock);

    int t = ticketAmout;

    if (t > 0) {
        printf("One ticket sold\n");
        t--;
    } else {
        printf("Ticket sold out\n");
    }

    ticketAmout = t;

    // 解锁
    pthread_mutex_unlock(&lock);

    pthread_exit(0);
}

int main(int argc, char const *argv[]) {
    pthread_t ticketAgent_tid[2];

    for (int i = 0; i < 2; i++) {
        pthread_create(ticketAgent_tid + i, NULL, ticketAgent, NULL);
    }

    for (int i = 0; i < 2; i++) {
        pthread_join(ticketAgent_tid[i], NULL);
    }

    sleep(1);
    printf("The left ticket is %d\n", ticketAmout);
    pthread_mutex_destroy(&lock);
    return 0;
}
