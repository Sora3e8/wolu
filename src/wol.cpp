#include "mac_parser.hpp"
#include "magic_generator.hpp"
#include "udp_sender.hpp"
#include <stdio.h>

int main(int argc, char** argv)
{
  unsigned char mac_addr[6] { };
  unsigned char data[102] { };
  size_t mac_size = sizeof(mac_addr) / sizeof(unsigned char);
  size_t data_size = sizeof(data) / sizeof(unsigned char);

  // Parse the given mac address
  if (parse_mac((unsigned char*)&mac_addr, argv[2]) != 0) return 1;
  generate_magic((unsigned char*)&data, (unsigned char*)&mac_addr, mac_size);
  send_udp(argv[1], data, data_size);
  printf("Sent magic packet\n");
}
