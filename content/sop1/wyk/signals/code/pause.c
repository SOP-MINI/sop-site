#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

volatile sig_atomic_t caught = 0;

void handler(int sig) {
  (void)sig;
  caught++;
  const char msg[] = "Signal received!\n";
  write(STDOUT_FILENO, msg, sizeof(msg) - 1);
}

int main(int argc, const char **argv) {
  printf("[%d] Hello, world!\n", getpid());

  struct sigaction sa;
  memset(&sa, 0, sizeof(sa));

  sa.sa_handler = handler;
  int ret = sigaction(SIGINT, &sa, NULL);
  if (ret < 0) {
    perror("sigaction(): ");
    return 1;
  }

  long iters = 1000000000L;
  int loops = 0;
  while (1) {
    printf("loop %d (caught %d)\n", loops++, caught);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    // CPU bound loop
    for (volatile long i = 0; i < iters; ++i)
      ;
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Auto-tune loop iterations to take 0.5s
    double elapsed =
        (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    if (elapsed > 0)
      iters = (long)(iters * 0.5 / elapsed);

    pause();
  }

  return 1;
}
