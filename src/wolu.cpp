#include "wolu.hpp"
#include "mac_parser.hpp"
#include "magic_generator.hpp"
#include "udp_sender.hpp"
#include <cstring>
#include <stdio.h>

#define TRM_CRED "\x1B[31m"
#define TRM_CCLR "\x1B[0m"

bool DEBUG_MODE = false;

int handler(int argc, char* argv[])
{
  size_t size = sizeof(handlers) / sizeof(Handler);

  for (size_t i = 0; i < size; i++)
  {
    for (int ac = 1; ac < (argc); ac++)
    {
      if (strcmp(argv[ac], handlers[i].arg) == 0 || strcmp(argv[ac], handlers[i].argl) == 0)
      {
        int res = handlers[i].func(argc, argv);
        if (res != 0 || handlers[i].func == &help) return res;
      }
    }
  }

  // Default handler
  if (memcmp(argv[1], "--", 1) != 0 && memcmp(argv[1], "--", 2) != 0)
  {

    // Verify if the mac address argument was passed
    if ((argc - 1) < 2)
    {
      fprintf(stderr, TRM_CRED "Missing mac address argument.\n\n" TRM_CCLR);
      help(argc, argv);
      return 1;
    }

    return send_wol(argc, argv);
  }

  fprintf(stderr, TRM_CRED "Unknown option: %s\n\n" TRM_CCLR, argv[1]);
  help(argc, argv);

  return 1;
};

// Debug flag switches the sende to DEBUG_PORT, needed for tests to move it from privileged port
int set_debug(int argc, char* argv[])
{
  DEBUG_MODE = true;
  return 0;
}

int help(int argc, char* argv[])
{
  printf("Wake-on-LAN utility to remotely power on a machine.\n");
  printf("Usage: %s <interface> <mac-address>\n", EXECUTABLE_NAME);
  printf("\nAvailable options:\n");

  for (size_t i = 0; i < (sizeof(handlers) / sizeof(Handler)); i++)
  {
    printf("  %s, %s\n\t%s\n", handlers[i].argl, handlers[i].arg, handlers[i].descr);
  }

  return 0;
}

int send_wol(int argc, char** argv)
{
  unsigned char mac_addr[6] { };
  unsigned char data[102] { };

  size_t mac_size = sizeof(mac_addr) / sizeof(unsigned char);
  size_t data_size = sizeof(data) / sizeof(unsigned char);

  // Parse the given mac address
  if (parse_mac((unsigned char*)&mac_addr, argv[2]) != 0) return 1;

  // Generate magic packet
  if (generate_magic((unsigned char*)&data, (unsigned char*)&mac_addr, mac_size) != 0)
  {
    help(argc, argv);
    return 1;
  }

  int res = send_udp(argv[1], data, data_size, DEBUG_MODE);
  if (res == 0) printf("Sent magic packet\n");

  return res;
}

int main(int argc, char** argv)
{
  if ((argc - 1) < 1 || (argc - 1) > 3)
  {
    fprintf(stderr, TRM_CRED "Invalid usage \n" TRM_CCLR);
    help(argc, argv);
    return 1;
  }

  return handler(argc, argv);
}
