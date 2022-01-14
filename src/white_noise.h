#ifndef _WHITE_NOISE_H
#define _WHITE_NOISE_H

#include <SDL.h>

#define FREQ 48000

void white_noise_callback(void *userdata, Uint8 *stream, int len);
void white_noise(Sint16 *stream, size_t len);

#endif // ! _WHITE_NOISE_H
