#include "broadcast_faddress.hpp"
#include <cstring>
#include <errno.h>
#include <ifaddrs.h>
#include <stdio.h>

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
