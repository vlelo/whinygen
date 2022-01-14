#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <SDL.h>
#include <gtk/gtk.h>

#include "SDL_audio.h"
#include "mersenne.h"
#include "white_noise.h"
#include "app.h"

//------------------------------------------------------------------//
//                               Main                               //
//------------------------------------------------------------------//

int main(int argc, char *argv[])
{
  GtkApplication *app;
  int status;

  seed_mt(generate_seed());

  if (SDL_Init(SDL_INIT_AUDIO) < 0) {
    fprintf(stderr,
            "ERROR: could not initialize SDL: %s\n",
            SDL_GetError());
    exit(EXIT_FAILURE);
  }

  SDL_AudioSpec desired = {
    .freq = FREQ,
    .format = AUDIO_U16LSB,
    .channels = 1,
    .callback = white_noise_callback,
  };

  if (SDL_OpenAudio(&desired, NULL) < 0) {
    fprintf(stderr,
            "ERROR: could not open audio device: %s\n",
            SDL_GetError());
    exit(EXIT_FAILURE);
  }

  app = gtk_application_new("xyz.vleo.whinygen", G_APPLICATION_FLAGS_NONE);
  g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
  status = g_application_run(G_APPLICATION(app), argc, argv);

	// SDL_PauseAudio(0);
	//
	// while (1) {
	//
	// }
	//
  SDL_Quit();
  g_object_unref(app);

  return status;
}
