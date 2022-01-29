#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <SDL.h>
#include <gtk/gtk.h>

#include "SDL_audio.h"
#include "app.h"
#include "mersenne.h"
#include "white_noise.h"

//------------------------------------------------------------------//
//                               Main                               //
//------------------------------------------------------------------//

int main(int argc, char *argv[])
{
  (void) argc;
  (void) argv;

  GtkApplication *app;
  int status = 0;

  // seed_mt(generate_seed());
  //
  // if (SDL_Init(SDL_INIT_AUDIO) < 0) {
  //   fprintf(stderr,
  //           "ERROR: could not initialize SDL: %s\n",
  //           SDL_GetError());
  //   exit(EXIT_FAILURE);
  // }
  //
  // SDL_AudioDeviceID dev;
  // SDL_AudioSpec desired = {
  //   .freq = FREQ,
  //   .format = AUDIO_S16LSB,
  //   .channels = 1,
  //   .callback = white_noise_callback,
  //   .userdata = NULL,
  // };
  // SDL_AudioSpec obtained;
  //
  // if ((dev = SDL_OpenAudioDevice(
  //        NULL, 0, &desired, &obtained, SDL_AUDIO_ALLOW_ANY_CHANGE))
  //        ==
  //     0)
  // {
  //   fprintf(stderr,
  //           "ERROR: could not open audio device: %s\n",
  //           SDL_GetError());
  //   exit(EXIT_FAILURE);
  // };

  audioData_t *audio_data = malloc(sizeof(audioData_t));
  audio_data->callback = WHITE_NOISE_PASSIVE;
  audio_data->freq = 440;
  audio_data->gain = 4.0;

  app = gtk_application_new("xyz.vleo.whinygen",
                            G_APPLICATION_FLAGS_NONE);
  g_signal_connect(app, "activate", G_CALLBACK(activate), audio_data);
  status = g_application_run(G_APPLICATION(app), argc, argv);

  // SDL_PauseAudioDevice(dev, 0);
  //
  // bool quit = false;
  // SDL_Event pEvent;
  // while (!quit) {
  //   while (SDL_PollEvent(&pEvent)) /* handle events here */ {
  //     if (pEvent.type == SDL_QUIT) {
  //       quit = true;
  //     }
  //   }
  // }

  SDL_Quit();
  free(audio_data);
  g_object_unref(app);

  return status;
  // return 0;
}
