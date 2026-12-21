#ifndef BROADCAST_FADDR_HPP
#define BROADCAST_FADDR_HPP

#include <arpa/inet.h>
int get_broadcaddr(const char* iface_name, in_addr* addr_out);

#endif
