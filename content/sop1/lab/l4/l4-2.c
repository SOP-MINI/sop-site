#include <pthread.h>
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

#define TABLE_SIZE 10
#define MAX_INPUT 128
#define OP_DELAY 2

struct kv_store
{
    int table[TABLE_SIZE];
    pthread_rwlock_t rwlock;
};

struct thread_args
{
    struct kv_store *store;
    int key;
    int value;
};

void usage(const char *pname)
{
    fprintf(stderr, "Usage: %s <num_operations > 0>\n", pname);
    exit(EXIT_FAILURE);
}

void *reader_func(void *arg)
{
    struct thread_args *args = (struct thread_args *)arg;
    printf("[Reader] Waiting to read [%d]...\n", args->key);
    HANDLE_ERR(pthread_rwlock_rdlock(&args->store->rwlock));

    printf("[Reader] Reading [%d]...\n", args->key);
    sleep(OP_DELAY);

    printf("[Reader] table[%d] = %d\n", args->key, args->store->table[args->key]);

    HANDLE_ERR(pthread_rwlock_unlock(&args->store->rwlock));
    free(args);
    return NULL;
}

void *writer_func(void *arg)
{
    struct thread_args *args = (struct thread_args *)arg;
    printf("[Writer] Waiting to set [%d] = %d...\n", args->key, args->value);
    HANDLE_ERR(pthread_rwlock_wrlock(&args->store->rwlock));

    printf("[Writer] Updating [%d]...\n", args->key);
    sleep(OP_DELAY);

    args->store->table[args->key] = args->value;
    printf("[Writer] table[%d] = %d\n", args->key, args->store->table[args->key]);

    HANDLE_ERR(pthread_rwlock_unlock(&args->store->rwlock));
    free(args);
    return NULL;
}

void do_work(int max_ops)
{
    struct kv_store store = {.table = {0}};
    HANDLE_ERR(pthread_rwlock_init(&store.rwlock, NULL));

    pthread_t *threads = malloc(sizeof(pthread_t) * max_ops);
    if (threads == NULL)
        ERR("malloc");

    int ops = 0;
    char input[MAX_INPUT];
    puts("Commands: get <0-9> | set <0-9> <value> | quit");
    while (ops < max_ops)
    {
        if (fgets(input, MAX_INPUT, stdin) == NULL)
        {
            if (feof(stdin))
                break;
            ERR("fgets");
        }
        char cmd[16];
        int key, value = 0;
        if (sscanf(input, "%15s", cmd) != 1)
            continue;
        if (strcmp(cmd, "quit") == 0)
            break;

        void *(*func)(void *) = NULL;
        if (strcmp(cmd, "get") == 0 && sscanf(input, "%15s %d", cmd, &key) == 2 && key >= 0 && key < TABLE_SIZE)
            func = reader_func;
        else if (strcmp(cmd, "set") == 0 && sscanf(input, "%15s %d %d", cmd, &key, &value) == 3 && key >= 0 &&
                 key < TABLE_SIZE)
            func = writer_func;
        else
        {
            fputs("Invalid command. Use: get <0-9> | set <0-9> <value> | quit\n", stderr);
            continue;
        }

        struct thread_args *args = malloc(sizeof(struct thread_args));
        if (args == NULL)
            ERR("malloc");
        args->store = &store;
        args->key = key;
        args->value = value;
        HANDLE_ERR(pthread_create(&threads[ops++], NULL, func, args));
    }

    for (int i = 0; i < ops; i++)
        HANDLE_ERR(pthread_join(threads[i], NULL));
    free(threads);
    HANDLE_ERR(pthread_rwlock_destroy(&store.rwlock));
}

int main(int argc, char **argv)
{
    if (argc != 2)
        usage(argv[0]);
    int max_ops = atoi(argv[1]);
    if (max_ops <= 0)
        usage(argv[0]);

    do_work(max_ops);
    fprintf(stderr, "Program has terminated.\n");
    return EXIT_SUCCESS;
}
