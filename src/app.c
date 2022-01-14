#include <SDL.h>

#include "app.h"
#include "mersenne.h"
#include "white_noise.h"

void audio_pause(GtkWidget *widget, gpointer data)
{
	(void) widget;
	(void) data;

  SDL_PauseAudio(0);
}

void activate(GtkApplication *app, gpointer user_data)
{
	(void) user_data;

  GtkWidget *window;
  GtkWidget *button;
  GtkWidget *box;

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


  // SDL_PauseAudio(0);

  // bool quit = false;
  // while (!quit) {
  //   SDL_Event event;
  //   while (SDL_PollEvent(&event)) {
  //     switch (event.type) {
  //     case SDL_QUIT: {
  //       quit = true;
  //     } break;
  //     }
  //   }
  // }


  gtk_widget_show(window);
}
