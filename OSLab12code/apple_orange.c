/* apple_orange.c 苹果-橘子问题 */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define ROUNDS 5

sem_t plate;
sem_t apple;
sem_t orange;

void *dad(void *arg) {
    for (int i = 1; i <= ROUNDS; i++) {
        // prepare an apple
        sem_wait(&plate);
        printf("[爸爸] 放入第 %d 个苹果\n", i);
        sem_post(&apple);
        usleep(150000);
    }
    pthread_exit(0);
}

void *mom(void *arg) {
    for (int i = 1; i <= ROUNDS; i++) {
        // prepare an orange
        sem_wait(&plate);
        printf("[妈妈] 放入第 %d 个橘子\n", i);
        sem_post(&orange);
        usleep(200000);
    }
    pthread_exit(0);
}

void *daughter(void *arg) {
    for (int i = 1; i <= ROUNDS; i++) {
        sem_wait(&apple);
        printf("[女儿] 吃掉第 %d 个苹果\n", i);
        sem_post(&plate);
        usleep(180000);
    }
    pthread_exit(0);
}

void *son(void *arg) {
    for (int i = 1; i <= ROUNDS; i++) {
        sem_wait(&orange);
        printf("[儿子] 吃掉第 %d 个橘子\n", i);
        sem_post(&plate);
        usleep(220000);
    }
    pthread_exit(0);
}

int main(void) {
    pthread_t dad_tid, mom_tid, son_tid, daughter_tid;

    sem_init(&plate, 0, 1);
    sem_init(&apple, 0, 0);
    sem_init(&orange, 0, 0);

    pthread_create(&dad_tid, NULL, dad, NULL);
    pthread_create(&mom_tid, NULL, mom, NULL);
    pthread_create(&son_tid, NULL, son, NULL);
    pthread_create(&daughter_tid, NULL, daughter, NULL);

    pthread_join(dad_tid, NULL);
    pthread_join(mom_tid, NULL);
    pthread_join(son_tid, NULL);
    pthread_join(daughter_tid, NULL);

    sem_destroy(&plate);
    sem_destroy(&apple);
    sem_destroy(&orange);
    return 0;
}
