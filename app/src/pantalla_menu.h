#ifndef PANTALLA_MENU_H
#define PANTALLA_MENU_H

#include <stdbool.h>

#include <SDL3/SDL.h>

// Integrated menu bar for Pantalla Espejo (Windows only).
//
// The mirror window belongs to scrcpy, so a menu built by the configurator
// process cannot live in it: the clicks would arrive at scrcpy, which
// would not know what to do with them. This module builds the same menu
// (Video, Audio, Ventana, Conexion, Control, Grabar, Detener espejo,
// Configuracion) inside scrcpy itself, with the same command IDs as the
// configurator, and forwards every chosen command to the configurator
// window with a registered window message.
//
// The configurator passes what this module needs through the environment
// when it starts scrcpy.exe:
//   PANTALLA_ESPEJO_HWND   configurator window handle (decimal)
//   PANTALLA_ESPEJO_STATE  current settings, e.g.
//     "res=1080;fps=60;codec=h264;bitrate=12;audio=mirror;acodec=opus;
//      fs=0;ontop=0;borderless=0;screenoff=0;awake=1;wifi=0;readonly=0;
//      record=0"
// Without PANTALLA_ESPEJO_HWND, no menu is installed and scrcpy behaves
// exactly like the official build.

// Install the menu bar on the SDL window. Must be called on the main
// thread, after the window is created. Returns true if a menu was
// installed.
bool
sc_pantalla_menu_install(SDL_Window *window);

// Show or hide the menu bar. Hidden in fullscreen (the menu would take
// space from the video), shown again when leaving fullscreen.
void
sc_pantalla_menu_set_visible(bool visible);

#endif
