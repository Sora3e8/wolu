
#include "mac_parser.hpp"
#include <stdio.h>

int parse_mac(unsigned char* out, char* mac_str)
{
  unsigned char* ma = out;
  unsigned char* mb = out + 1;
  unsigned char* mc = out + 2;
  unsigned char* md = out + 3;
  unsigned char* me = out + 4;
  unsigned char* mf = out + 5;
  if (sscanf(mac_str, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx", ma, mb, mc, md, me, mf) != 6)
  {
    printf("Failed to parse the mac address\n");
    return 1;
  }

  return 0;
}
