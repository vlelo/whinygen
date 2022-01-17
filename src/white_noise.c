#include "white_noise.h"
#include "mersenne.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

void white_noise_callback(void *userdata, Uint8 *stream, int len)
{
  (void) userdata;

  assert(len % 2 == 0);

	int16_t sound;

	for (int i = 0; i < len; i++) {
		sound = extract_number();
		memcpy(stream + i, &sound, sizeof(sound));
	}
}
