#include "broadcast_faddress.hpp"
#include "mac_parser.hpp"
#include "magic_generator.hpp"
#include <cerrno>
#include <cstring>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char** argv)
{
  unsigned char mac_addr[6] { };
  unsigned char data[102] { };
  size_t mac_size = sizeof(mac_addr) / sizeof(unsigned char);
  size_t data_size = sizeof(data) / sizeof(unsigned char);
  int opt = 1;
  int sock = -1;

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
  dst.sin_port = htons(7);

  // Parse the given mac address
  if (parse_mac((uint8_t*)&mac_addr, argv[2]) != 0) return 1;

  // Get broadcast address where we send the magic packet
  int get_broadcaddr_res = get_broadcaddr(argv[1], &dst.sin_addr);

  if (get_broadcaddr_res)
  {
    close(sock);
    return 1;
  }

  char* human_ip = inet_ntoa(dst.sin_addr);
  printf("Broadcast address: %s\n", human_ip);

  generate_magic((unsigned char*)&data, (unsigned char*)&mac_addr, mac_size);
  sendto(sock, (void*)&data, data_size, 0, (const sockaddr*)&dst, sizeof(dst));
  printf("Sent magic packet\n");

  close(sock);
}
