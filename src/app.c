#include <stdlib.h>
#include <stdbool.h>

#include <SDL.h>

#include "app.h"
#include "mersenne.h"
#include "white_noise.h"

static SDL_AudioDeviceID device;
static enum {
	PLAYING = 0,
	PAUSED = 1,
} device_state;

void audio_pause(GtkWidget *widget, gpointer data)
{
  (void) widget;
	(void) data;

	device_state = !device_state;

  SDL_PauseAudioDevice(device, device_state);
}

static SDL_AudioDeviceID init_SDL(void)
{
  if (SDL_Init(SDL_INIT_AUDIO) < 0) {
    fprintf(stderr,
            "ERROR: could not initialize SDL: %s\n",
            SDL_GetError());
    // exit(EXIT_FAILURE);
    return 0;
  }

  SDL_AudioDeviceID dev;
  SDL_AudioSpec desired = {
    .freq = FREQ,
    .format = AUDIO_S16LSB,
    .channels = 1,
    .callback = white_noise_callback,
    .userdata = NULL,
  };

  if ((dev = SDL_OpenAudioDevice(
         NULL, 0, &desired, NULL, SDL_AUDIO_ALLOW_ANY_CHANGE)) == 0)
  {
    fprintf(stderr,
            "ERROR: could not open audio device: %s\n",
            SDL_GetError());
    // exit(EXIT_FAILURE);
    return 0;
  }

  return dev;
}

void activate(GtkApplication *app, gpointer user_data)
{
  (void) user_data;

  GtkWidget *window;
  GtkWidget *button;
  GtkWidget *box;

  seed_mt(generate_seed());
  device = init_SDL();
	device_state = PLAYING;

  SDL_PauseAudioDevice(device, 0);

  window = gtk_application_window_new(app);
  gtk_window_set_title(GTK_WINDOW(window), "Whinygen");
  gtk_window_set_default_size(GTK_WINDOW(window), 200, 200);

  box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_set_halign(box, GTK_ALIGN_CENTER);
  gtk_widget_set_valign(box, GTK_ALIGN_CENTER);

  gtk_window_set_child(GTK_WINDOW(window), box);

  button = gtk_button_new_with_label("Toggle");

  g_signal_connect(button, "clicked", G_CALLBACK(audio_pause), NULL);
  // g_signal_connect_swapped( button, "clicked",
  // G_CALLBACK(gtk_window_destroy), window);

  gtk_box_append(GTK_BOX(box), button);

  gtk_widget_show(window);
}
