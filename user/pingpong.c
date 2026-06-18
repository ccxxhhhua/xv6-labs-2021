#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid;
  int p2c[2]; // parent to child
  int c2p[2]; // child to parent
  char buf;

  pipe(p2c);
  pipe(c2p);

  pid = fork();
  if (pid < 0) {
    fprintf(2, "fork failed\n");
    close(p2c[0]);
    close(p2c[1]);
    close(c2p[0]);
    close(c2p[1]);
    exit(1);
  } else if (pid == 0) {
    // child
    close(p2c[1]);
    close(c2p[0]);
    read(p2c[0], &buf, 1);
    printf("%d: received ping\n", getpid());
    write(c2p[1], "p", 1); // send pong to parent
    close(p2c[0]);
    close(c2p[1]);
  } else {
    // parent
    close(p2c[0]);
    close(c2p[1]);
    write(p2c[1], "p", 1); // send ping to child
    read(c2p[0], &buf, 1);
    printf("%d: received pong\n", getpid());
    printf("child: %d\n", pid);
    close(p2c[1]);
    close(c2p[0]);
  }
  exit(0);
}