#include "testkit.hpp"
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

extern char** environ;

int getrandom(void* buffer, size_t size, int flags)
{
  srand(time(NULL));
  for (size_t i = 0; i < size; i++)
  {
    *(((unsigned char*)buffer) + i) = rand() % 256;
  }

  return 0;
}

int magic(int argc, char* argv[])
{
  // Tool buffers
  unsigned char r_addr[6];
  char random_mac[19];

  // Hardcoded constants
  const char* ifname = "lo";
  const char* args[] = { ROOTBIN_NAME, ifname, random_mac, "--debug", NULL };
  const char* args2[] = { "wol_probe", random_mac, NULL };

  getrandom(r_addr, sizeof(r_addr), 0);
  snprintf(random_mac, sizeof(random_mac), "%02x:%02x:%02x:%02x:%02x:%02x", r_addr[0], r_addr[1], r_addr[2], r_addr[3], r_addr[4], r_addr[5]);
  pid_t sp, sp2 = -1;
  int s, s2, status, status2 = 0;

  s = posix_spawnp(&sp, args[0], NULL, NULL, (char* const*)args, environ);
  s2 = posix_spawnp(&sp2, args2[0], NULL, NULL, (char* const*)args2, environ);

  if (s != 0)
  {
    fprintf(stderr, "Failed to run binary, %s (errno %d)\n", strerror(s), s);
    fprintf(stderr, "Binary name: %s\n", ROOTBIN_NAME);
    return 1;
  }

  if (s2 != 0)
  {
    fprintf(stderr, "(2) Failed to run binary, %s (errno %d)\n", strerror(s2), s2);
    return 1;
  }
  waitpid(sp, &status, 0);
  waitpid(sp2, &status2, 0);
  status = WEXITSTATUS(status);
  status2 = WEXITSTATUS(status2);
  printf("Exit status code: %i\n", status);
  printf("Exit status code2: %i\n", status2);

  return (status != 0 | status != 0);
}

int help(int, char**)
{
  printf("Usage: %s [OPTION] ...\n", EXECUTABLE_NAME);
  printf("%s created for [%s]\n\nAvailable options:\n", EXECUTABLE_NAME, ROOTBIN_NAME);

  for (size_t i = 0; i < (sizeof(handlers) / sizeof(Handler)); i++)
  {
    printf("  %s\n\t%s\n", handlers[i].arg, handlers[i].descr);
  }

  return 0;
}

int handler(int argc, char* argv[])
{
  size_t size = sizeof(handlers) / sizeof(Handler);
  for (size_t i = 0; i < size; i++)
  {
    if (strcmp(argv[1], handlers[i].arg) == 0)
    {
      return handlers[i].func(argc, argv);
    }
  }

  printf("Unknown option: %s\n\n", argv[1]);
  help(argc, argv);

  return 1;
};

int set_paths(const char* dirs[])
{
  size_t dir_c = 0;

  // Clear paths
  setenv("PATH", "", 1);
  size_t new_size = 0;
  unsigned char* paths = new unsigned char[] { "" };

  while (true)
  {

    if (dirs[dir_c] == NULL) break;

    if (strchr(dirs[dir_c], ':') != NULL)
    {
      fprintf(stderr, "Invalid record in PATH\n");
      delete[] paths;
      return 1;
    }
    new_size = snprintf(nullptr, 0, "%s%s%s", paths, (dir_c > 0 ? ":" : ""), dirs[dir_c]) + 1;
    unsigned char* n_paths = new unsigned char[new_size] { };
    snprintf((char*)n_paths, new_size, "%s%s%s", paths, (dir_c > 0 ? ":" : ""), dirs[dir_c]);
    if (paths != nullptr)
    {
      delete[] paths;
      paths = nullptr;
    }
    paths = n_paths;

    dir_c++;
  }

  if (new_size == 0) return 1;
  setenv("PATH", (char*)paths, 1);
  delete[] paths;

  return 0;
}

int main(int argc, char* argv[])
{
  const char* new_paths[] = { BINARY_DIR, BINARY_DIR "/tests/wol_probe", NULL };
  set_paths(new_paths);
  if ((argc - 1) < 1)
  {
    printf("Invaid usage\n");
    help(argc, argv);
    return 1;
  }

  return handler(argc, argv);
}
