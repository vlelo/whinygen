#ifndef _WHITE_NOISE_H
#define _WHITE_NOISE_H

#include <SDL.h>

#define FREQ 48000

void white_noise_callback(void *userdata, Uint8 *stream, int len);

#endif // ! _WHITE_NOISE_H
