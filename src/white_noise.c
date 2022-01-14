#include "white_noise.h"
#include "mersenne.h"

void white_noise_callback(void *userdata, Uint8 *stream, int len)
{
  (void) userdata;
  assert(len % 2 == 0);
  white_noise((Sint16 *) stream, (size_t) len);
}

void white_noise(Sint16 *stream, size_t len)
{
  for (register size_t i = 0; i < len; i++) {
    stream[i] = (((uint16_t) extract_number()) << 10);
  }
}
