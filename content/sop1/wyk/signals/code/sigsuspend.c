#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

volatile sig_atomic_t sig_received = 0;

void handler(int sig) {
  (void)sig;
  const char msg[] = "\n\nSignal received!\n\n";
  write(STDOUT_FILENO, msg, sizeof(msg) - 1);
  sig_received = 1;
}

int main(int argc, const char **argv) {
  printf("[%d] Hello, world!\n", getpid());

  struct sigaction sa;
  memset(&sa, 0, sizeof(sa));

  sa.sa_handler = handler; // TODO: SIG_IGN
  int ret = sigaction(SIGINT, &sa, NULL);
  if (ret < 0) {
    perror("sigaction(): ");
    return 1;
  }

  sigset_t mask, old_mask;
  sigemptyset(&mask);
  sigaddset(&mask, SIGINT);
  sigprocmask(SIG_BLOCK, &mask, &old_mask);

  while (!sig_received) {
    printf("loop\n");
    // multiple signal handler calls could be executed here
    sigsuspend(&old_mask);
  }

  printf("Exiting!\n");

  return 1;
}
