#include "white_noise.h"
#include "mersenne.h"

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

typedef struct state {
  bool high;
  size_t sample;
} state_t;

static state_t state = {
  .high = false,
  .sample = 0,
};

static void (*callbacks[N_CALLBACKS])(Uint16*, size_t, size_t) = {
	[WHITE_NOISE] = white_noise,
	[SQUARE_WAVE] = square_wave,
	[SIN_WAVE] = sin_wave,
};

void sdl_audio_callback(void *userdata, Uint8 *stream, int len)
{
	audioData_t *data = userdata;

  assert(len % 2 == 0);

  // white_noise((Uint16*) stream, len);
	// square_wave((Uint16*) stream, len, data->freq);
	callbacks[data->callback]((Uint16*) stream, len, data->freq);
}

void white_noise(Uint16 *stream, size_t len, size_t freq)
{
	(void) freq;

  for (register size_t i = 0; i < len; i++) {
    stream[i] = (extract_number() & ((1 << 10) - 1));
  }
}

void square_wave(Uint16 *stream, size_t len, size_t freq)
{
	size_t sampleN = SAMP_FREQ / (2 * freq);

  for (register size_t i = 0; i < len; i++) {
    stream[i] = (1 << 10) * (state.high * 2 - 1);
		if (state.sample++ >= sampleN) {
			state.high = !state.high;
			state.sample = 0;
		}
  }
}

void sin_wave(Uint16 *stream, size_t len, size_t freq)
{
	size_t sampleN = SAMP_FREQ / freq;

  for (register size_t i = 0; i < len; i++) {
    stream[i] = (Uint16) (INT16_MAX * sin(F_I_DIVISION(state.sample, sampleN) * M_PI * 2)) & ((1<<10) - 1);
		if (state.sample++ >= sampleN) {
			state.sample = 0;
		}
  }
}
