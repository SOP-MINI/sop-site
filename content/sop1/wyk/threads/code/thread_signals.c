#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void sigint_handler(int signo) {
  (void)signo;
  pthread_t tid = pthread_self();
  char txt[100];
  int n = snprintf(txt, sizeof(txt), "[%lu] Thread received SIGINT\n", tid);
  write(STDOUT_FILENO, txt, n);
}

void do_stuff() {
  for (int i = 0; i < 3; ++i) {
    pause();
    printf("[%lu] Thread woken up by signal %d/3\n", pthread_self(), i + 1);
  }
}

void *thread_work(void *arg) {
  printf("[%lu] Hello from a worker thread!\n", pthread_self());
  do_stuff();
  printf("[%lu] Bye from a worker thread!\n", pthread_self());
  return NULL;
}

#define WORKER_THREADS 2

int main() {

  struct sigaction sa;
  memset(&sa, 0, sizeof(struct sigaction));
  sa.sa_handler = sigint_handler;

  int err;

  if (sigaction(SIGINT, &sa, NULL) < 0) {
    perror("sigaction()");
    return 1;
  }

  pthread_t tid[WORKER_THREADS];

  for (int i = 0; i < WORKER_THREADS; ++i) {
    if ((err = pthread_create(&tid[i], NULL, thread_work, NULL)) != 0) {
      fprintf(stderr, "pthread_create(): %s\n", strerror(err));
      return 1;
    }
  }

  do_stuff();

  // TODO: Uncomment
  sigset_t set;
  sigemptyset(&set);
  sigaddset(&set, SIGINT);
  pthread_sigmask(SIG_BLOCK, &set, NULL);

  for (int i = 0; i < WORKER_THREADS; ++i) {
    if ((err = pthread_join(tid[i], NULL)) != 0) {
      fprintf(stderr, "pthread_join(): %s\n", strerror(err));
    }
  }

  return 0;
}
