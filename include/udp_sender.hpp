#ifndef UDP_SENDER_HPP
#define UDP_SENDER_HPP
#include <cstddef>

int send_udp(char* ifname, unsigned char* data, size_t size, bool debug);

#endif
