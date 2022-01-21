#ifndef _WHITE_NOISE_H
#define _WHITE_NOISE_H

#include <SDL.h>
#include <stddef.h>

#ifndef M_PI
#    define M_PI 3.14159265358979323846
#endif

#define F_I_DIVISION(a, b) (((double) a) / ((double) b))

#define SAMP_FREQ 48000
#define M_2PI_FS (2.0 * M_PI * (double) SAMP_FREQ)
// #define VOLUME_MASK (0b1000001111111111)
#define VOLUME_MASK (((1 << 10) - 1) | 1 << 15)

enum Audio_Callback {
	WHITE_NOISE,
	SQUARE_WAVE,
	SIN_WAVE,
	N_CALLBACKS,
};

typedef struct audio_data {
	size_t freq;
	size_t callback;
} audioData_t;

void sdl_audio_callback(void *userdata, Uint8 *stream, int len);
void white_noise(int16_t *stream, size_t len, size_t freq);
void square_wave(int16_t *stream, size_t len, size_t freq);
void sin_wave(int16_t *stream, size_t len, size_t freq);

#endif // ! _WHITE_NOISE_H
