/* mutex.c 互斥锁编程题 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define BUF_SIZE 256

char buf[BUF_SIZE];       // 主线程与子线程共享的字符数组
int has_data = 0;         // 0: 等待子线程输入；1: 等待主线程读取输出
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// 子线程：接收键盘输入并写入共享数组
void *input_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        if (has_data == 0) {
            printf("请您输入字符，输入end退出程序\n");
            if (fgets(buf, sizeof(buf), stdin) == NULL) {
                strcpy(buf, "end");
            } else {
                buf[strcspn(buf, "\n")] = '\0'; // 去掉末尾换行符
            }
            has_data = 1; // 标记已有新数据供主线程读取

            if (strcmp(buf, "end") == 0) {
                pthread_mutex_unlock(&lock);
                break; // 输入 end 后子线程退出
            }
            pthread_mutex_unlock(&lock);
        } else {
            pthread_mutex_unlock(&lock);
            usleep(1000);
        }
    }
    pthread_exit(NULL);
}

// 主线程：读取共享数组并输出字符串及其长度，读到 end 时结束
int main(void) {
    pthread_t tid;
    if (pthread_create(&tid, NULL, input_thread, NULL) != 0) {
        perror("pthread_create");
        return 1;
    }

    while (1) {
        pthread_mutex_lock(&lock);
        if (has_data == 1) {
            if (strcmp(buf, "end") == 0) {
                printf("程序正在退出\n");
                pthread_mutex_unlock(&lock);
                break;
            }
            printf("您输入的字符是:%s\n", buf);
            printf("您输入的字符长度为:%zu\n", strlen(buf));
            has_data = 0; // 读取完毕，允许子线程接收下一轮输入
            pthread_mutex_unlock(&lock);
        } else {
            pthread_mutex_unlock(&lock);
            usleep(1000);
        }
    }

    pthread_join(tid, NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}
