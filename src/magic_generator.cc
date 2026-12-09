#include "magic_generator.hpp"
#include <cstring>

int generate_magic(unsigned char* magic_out, unsigned char* mac_addrin, size_t mac_size)
{
  memset((void*)magic_out, 0xFF, 6);
  for (size_t i = 0; i < 16; i++)
  {
    memcpy((void*)(magic_out + (i * 6) + 6), mac_addrin, mac_size);
  }

  return 0;
}
