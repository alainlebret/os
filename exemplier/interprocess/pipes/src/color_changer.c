/*
 * Unix System Programming Examples / Exemplier de programmation système Unix
 *
 * Copyright (C) 1995-2026 Alain Lebret
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <gtk/gtk.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

/**
 * @file color_changer.c
 * @brief A program that changes its background color based on input from a
 * named pipe.
 *
 * This program, color_changer.c, is a GTK-based application that creates 
 * a window and continuously reads color values from a named pipe. It changes
 * its background color to match the received color values, providing a 
 * dynamic visual display of colors. When receiving "FIN", it unlinks the 
 * pipe and terminates.
 *
 * GTK is not thread-safe: the widgets are only modified by the main thread.
 * The reading thread hands each color over with g_idle_add(), and
 * change_color() is then called by the main loop.
 */

#define COLORPIPE "colorpipe"
#define COLOR_NAME_SIZE 50

/* Style of the window, modified by the main thread only */
GtkCssProvider *provider;

/**
 * Main thread: changes the background color of the window, then frees the
 * name. An unknown color is reported and ignored.
 */
gboolean change_color(gpointer data) {
    char *color_name = data;
    GdkRGBA color;

    if (!gdk_rgba_parse(&color, color_name)) {
        fprintf(stderr, "Unknown color: %s\n", color_name);
    } else {
        char *rgba = gdk_rgba_to_string(&color);
        char *css = g_strdup_printf("window { background: %s; }", rgba);
        gtk_css_provider_load_from_data(provider, css, -1, NULL);
        g_free(css);
        g_free(rgba);
    }
    g_free(color_name);
    return G_SOURCE_REMOVE; /* called only once */
}

/**
 * Main thread: leaves the GTK main loop.
 */
gboolean quit(gpointer data) {
    (void) data;
    gtk_main_quit();
    return G_SOURCE_REMOVE;
}

/**
 * Reading thread: reads the color names until "FIN" or EOF.
 *
 * A pipe is a byte stream: a read() may return several names, or only a part
 * of one. Each name ends with '\0' (see color_sender.c): the characters are
 * kept until this mark.
 */
gpointer read_colors(gpointer data) {
    char block[COLOR_NAME_SIZE];
    char color_name[COLOR_NAME_SIZE];
    size_t length = 0;
    ssize_t bytes_read;
    gboolean end = FALSE;

    (void) data;
    /* Blocks until color_sender opens the other end: not in the main thread,
       so that the window is displayed meanwhile */
    int pipe_fd = open(COLORPIPE, O_RDONLY);
    if (pipe_fd == -1) {
        perror("Error opening the pipe for reading");
        exit(EXIT_FAILURE);
    }

    while (!end && (bytes_read = read(pipe_fd, block, sizeof(block))) > 0) {
        for (ssize_t i = 0; i < bytes_read && !end; i++) {
            if (block[i] != '\0') {
                if (length < sizeof(color_name) - 1) {
                    color_name[length++] = block[i];
                }
                continue;
            }
            color_name[length] = '\0'; /* end of a name */
            length = 0;
            if (strcmp(color_name, "FIN") == 0) {
                end = TRUE;
            } else {
                g_idle_add(change_color, g_strdup(color_name));
            }
        }
    }

    close(pipe_fd);
    g_idle_add(quit, NULL);
    return NULL;
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Color Changer");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 300);

    g_signal_connect(G_OBJECT(window), "destroy", G_CALLBACK(gtk_main_quit), NULL);

    /* Create the named pipe (EEXIST: it already exists, use it) */
    if (mkfifo(COLORPIPE, 0600) == -1 && errno != EEXIST) {
        perror("Error creating the pipe");
        exit(EXIT_FAILURE);
    }

    /* The background color is given by a style sheet */
    provider = gtk_css_provider_new();
    gtk_style_context_add_provider(gtk_widget_get_style_context(window),
                                   GTK_STYLE_PROVIDER(provider),
                                   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    gtk_widget_show_all(window);

    /*
     * Create a thread that reads the colors from the pipe, so that the main
     * thread is free for GTK.
     */
    g_thread_unref(g_thread_new("PipeThread", read_colors, NULL));

    gtk_main();

    /* "FIN" received or window closed: remove the named pipe */
    unlink(COLORPIPE);

    return EXIT_SUCCESS;
}
