#include "udp_sender.hpp"
#include "broadcast_faddress.hpp"
#include "unistd.h"
#include <cerrno>
#include <cstring>
#include <stdio.h>
#include <sys/socket.h>

const size_t DEBUG_PORT = 7777;

int send_udp(char* ifname, unsigned char* data, size_t size, bool debug)
{

  int opt = 1;
  int sock = -1;
  size_t port = 7;

  if (debug) port = DEBUG_PORT;

  sock = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock < 0)
  {
    fprintf(stderr, "failed to initialize socket: %s (errno %d)\n", strerror(errno), errno);
    return 1;
  }

  if (setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt)) != 0)
  {
    fprintf(stderr, "failed to initialize socket for broadcast: %s (errno %d)\n", strerror(errno), errno);
    return 1;
  }

  sockaddr_in dst;
  dst.sin_family = AF_INET;
  dst.sin_port = htons(port);

  // Get broadcast address where we send the magic packet
  int get_broadcaddr_res = get_broadcaddr(ifname, &dst.sin_addr);

  if (get_broadcaddr_res)
  {
    close(sock);
    return 1;
  }

  char* human_ip = inet_ntoa(dst.sin_addr);
  printf("Broadcast address: %s\n", human_ip);

  sendto(sock, (void*)data, size, 0, (const sockaddr*)&dst, sizeof(dst));
  close(sock);

  return 0;
}
