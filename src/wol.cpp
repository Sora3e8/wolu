#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

// To get the broadcast address the interface name is needed,
// so we do not needlessly flood all interfaces
int get_broadcaddr(const char* iface_name, in_addr* addr_out)
{
  bool iface_found = false;
  size_t ifname_size = strlen(iface_name);
  if (ifname_size < 2)
  {
    printf("Interface name too short\n");
    return 1;
  }

  ifaddrs* ifaces;

  if (getifaddrs(&ifaces) != 0)
  {
    fprintf(stderr, "failed to get network interfaces: %s (errno %d)\n", strerror(errno), errno);
    return 1;
  }

  ifaddrs* c_iface = ifaces;

  while (true)
  {
    // Bounds check not needed there memcmp already runs check against strlen
    if (strcmp(c_iface->ifa_name, iface_name) == 0)
    {
      if (c_iface->ifa_addr->sa_family != AF_INET) { goto next_iface; }
      iface_found = true;
      sockaddr* bcast_addr = c_iface->ifa_ifu.ifu_broadaddr;
      *addr_out = ((sockaddr_in*)bcast_addr)->sin_addr;
      break;
    }

  next_iface:
    if (c_iface->ifa_next != NULL)
    {
      c_iface = c_iface->ifa_next;
    }
    else
    {
      break;
    }
  }

  freeifaddrs(ifaces);

  if (!iface_found)
  {
    printf("Could not find interface %s\n", iface_name);
    return 1;
  }

  return 0;
}

int parse_mac(uint8_t* out, char* mac_str)
{
  uint8_t* ma = out;
  uint8_t* mb = out + 1;
  uint8_t* mc = out + 2;
  uint8_t* md = out + 3;
  uint8_t* me = out + 4;
  uint8_t* mf = out + 5;
  if (sscanf(mac_str, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx", ma, mb, mc, md, me, mf) != 6)
  {
    printf("Failed to parse the mac address\n");
    return 1;
  }

  return 0;
}

int generate_magic(unsigned char* magic_out, unsigned char* mac_addrin, size_t mac_size)
{
  memset((void*)magic_out, 0xFF, 6);
  for (size_t i = 0; i < 16; i++)
  {
    memcpy((void*)(magic_out + (i * 6) + 6), mac_addrin, mac_size);
  }

  return 0;
}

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
