#include "mac_parser.hpp"
#include <arpa/inet.h>
#include <bits/types/struct_timeval.h>
#include <cstring>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int verify_magic(unsigned char* packet, unsigned char* mac_addr)
{
  const unsigned char strong_bytes[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
  if (memcmp(strong_bytes, packet, sizeof(strong_bytes)) != 0)
    return 1;

  bool succ = true;
  for (size_t i = 0; i < 16; i++)
  {
    if (memcmp(packet + 6 + (i * 6), mac_addr, 6) != 0)
    {
      succ = false;
      break;
    }
  }
  if (!succ) fprintf(stderr, "Bad magic packet, mac address discrepancy found\n");
  return !succ;
}

int main(int argc, char* argv[])
{
  unsigned char buff[102] { };
  unsigned char mac_addr[6] { };

  if ((argc - 1) < 1)
  {
    fprintf(stderr, "Missing argument mac address\n");
    return 1;
  }

  if (parse_mac(mac_addr, argv[1]) != 0) return 1;

  int sock = socket(AF_INET, SOCK_DGRAM, 0);

  if (sock < 0)
  {
    fprintf(stderr, "Could not initalize socket.\n%s (errno %d)", strerror(errno), errno);
    return 1;
  }

  int res = 0;
  timeval recv_timeout { };
  recv_timeout.tv_usec = 10000; // uSec => 10msec

  res = setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &recv_timeout, sizeof(recv_timeout));
  sockaddr_in bind_addr { };
  in_addr lcl_addr { };
  bind_addr.sin_family = AF_INET;
  lcl_addr.s_addr = inet_addr("127.0.0.1");
  bind_addr.sin_addr = lcl_addr;
  bind_addr.sin_port = htons(7777);

  res = bind(sock, (sockaddr*)&bind_addr, sizeof(bind_addr));
  if (res != 0)
  {
    fprintf(stderr, "Could not bind socket\n%s (errno %d)\n", strerror(errno), errno);
    return 1;
  }
  sockaddr_in ret_addr { };
  socklen_t raddr_size { };

  for (size_t t = 0; t < 3; t++)
  {
    res = recvfrom(sock, buff, sizeof(buff), 0, (sockaddr*)&ret_addr, &raddr_size);
    if (res != -1) break;
  }
  if (res == -1)
  {
    if (errno == 11)
    {
      fprintf(stderr, "Magic probe timed out\n");
    }
    else
    {
      fprintf(stderr, "Did not receive any data\n %s (errno %d)\n", strerror(errno), errno);
    }
    return 1;
  }

  return verify_magic(buff, mac_addr);
}
