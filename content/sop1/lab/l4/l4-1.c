#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ERR(source) (perror(source), fprintf(stderr, "%s:%d\n", __FILE__, __LINE__), exit(EXIT_FAILURE))
#define HANDLE_ERR(func)                                                             \
    ({                                                                               \
        int __result = func;                                                         \
        if (__result)                                                                \
        {                                                                            \
            fprintf(stderr, #func);                                                  \
            fprintf(stderr, ": %s %s:%d\n", strerror(__result), __FILE__, __LINE__); \
            exit(EXIT_FAILURE);                                                      \
        }                                                                            \
    })

#define FS_NUM 5
#define MAX_INPUT 120

struct arguments
{
    int32_t time;
    sem_t *semaphore;
};

void *thread_func(void *arg)
{
    struct arguments *args = (struct arguments *)arg;
    uint32_t tt;
    fprintf(stderr, "Will sleep for %d\n", args->time);
    for (tt = args->time; tt > 0; tt = sleep(tt))
        ;
    puts("Wake up");
    sem_t *sem = args->semaphore;
    free(args);
    if (sem_post(sem) == -1)
        ERR("sem_post");
    return NULL;
}

void do_work(void)
{
    int32_t time;
    pthread_t thread;
    char input[MAX_INPUT];
    char cmd[16];
    struct arguments *args;
    sem_t semaphore;
    if (sem_init(&semaphore, 0, FS_NUM) != 0)
        ERR("sem_init");

    while (1)
    {
        puts("Please enter the number of seconds for the alarm delay (or 'quit'):");
        if (fgets(input, MAX_INPUT, stdin) == NULL)
        {
            if (feof(stdin))
                break;
            ERR("fgets:");
        }
        if (sscanf(input, "%15s", cmd) == 1 && strcmp(cmd, "quit") == 0)
            break;

        time = atoi(input);
        if (time <= 0)
        {
            fputs("Incorrect time specified\n", stderr);
            continue;
        }

        if (sem_trywait(&semaphore) == -1)
        {
            if (errno == EAGAIN)
            {
                fprintf(stderr, "Only %d alarms can be set at the time.\n", FS_NUM);
                continue;
            }
            ERR("sem_trywait");
        }

        if ((args = (struct arguments *)malloc(sizeof(struct arguments))) == NULL)
            ERR("malloc:");
        args->time = time;
        args->semaphore = &semaphore;
        HANDLE_ERR(pthread_create(&thread, NULL, thread_func, (void *)args));
        HANDLE_ERR(pthread_detach(thread));
    }

    for (int i = 0; i < FS_NUM; i++)
    {
        if (sem_wait(&semaphore) == -1)
            ERR("sem_wait");
    }
    if (sem_destroy(&semaphore) != 0)
        ERR("sem_destroy");
}

int main(void)
{
    do_work();
    fprintf(stderr, "Program has terminated.\n");
    pthread_exit(NULL);
}
