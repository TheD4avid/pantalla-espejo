#include "pantalla_menu.h"

#ifdef _WIN32

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>

#include <SDL3/SDL_system.h>

#include "util/env.h"
#include "util/log.h"

// Command IDs, identical to the configurator (launcher/PantallaEspejo.c),
// so a command chosen here means exactly the same as in its menus.
enum {
    ID_START = 1001, ID_STOP, ID_EXIT, ID_AUTOSTART,
    ID_RES_1080 = 1100, ID_RES_720, ID_RES_1440,
    ID_FPS_60 = 1120, ID_FPS_30,
    ID_CODEC_H264 = 1140, ID_CODEC_H265,
    ID_BITRATE_8 = 1160, ID_BITRATE_12, ID_BITRATE_16,
    ID_AUDIO_MIRROR = 1200, ID_AUDIO_DUP, ID_AUDIO_NONE,
    ID_ACODEC_OPUS = 1220, ID_ACODEC_AAC,
    ID_FULLSCREEN = 1300, ID_ALWAYSONTOP, ID_BORDERLESS,
    ID_TURNSCREENOFF, ID_STAYAWAKE,
    ID_CONN_USB = 1400, ID_CONN_WIFI, ID_CONN_WIFI_IP, ID_CONN_FIND,
    ID_READONLY = 1500,
    ID_RECORD = 1600,
    ID_SHORTCUTS = 1700, ID_ABOUT, ID_SHOW_CONFIG = 1800
};

// Registered window message shared with the configurator: both processes
// call RegisterWindowMessageA() with the same string, so Windows gives
// both the same message ID.
#define PE_MENU_MSG "PantallaEspejoMenuCmd"

static HWND g_hwnd;           // the mirror window
static HMENU g_menu;          // the menu bar attached to it
static HWND g_config_hwnd;    // the configurator window
static UINT g_msg_menu_cmd;   // registered message id
static bool g_menu_visible;

// The source file is UTF-8, but the ANSI menu APIs expect Windows-1252
// (Spanish Windows). Accents in menu labels therefore use octal \NNN escapes
// with the Windows-1252 byte, exactly like the configurator does
// (hex \xNN escapes would run into a following hex digit:
// "\xF3dec" parses as the out-of-range escape \xF3d).

static bool
state_is(const char *state, const char *key, const char *value) {
    // Match ";key=value;" inside ";state;"
    char wrapped[512];
    char needle[128];
    if (!state) {
        return false;
    }
    snprintf(wrapped, sizeof(wrapped), ";%s;", state);
    snprintf(needle, sizeof(needle), ";%s=%s;", key, value);
    return strstr(wrapped, needle) != NULL;
}

static void
check(HMENU menu, int id, bool checked) {
    CheckMenuItem(menu, id, MF_BYCOMMAND |
                  (checked ? MF_CHECKED : MF_UNCHECKED));
}

static HMENU
build_video_menu(const char *state) {
    HMENU m = CreatePopupMenu();
    HMENU sub = CreatePopupMenu();
    AppendMenuA(sub, MF_STRING, ID_RES_1080, "1080p (recomendado)");
    AppendMenuA(sub, MF_STRING, ID_RES_720, "720p");
    AppendMenuA(sub, MF_STRING, ID_RES_1440, "1440p (nativa)");
    check(sub, ID_RES_1080, state_is(state, "res", "1080"));
    check(sub, ID_RES_720, state_is(state, "res", "720"));
    check(sub, ID_RES_1440, state_is(state, "res", "1440"));
    AppendMenuA(m, MF_POPUP, (UINT_PTR) sub, "Resoluci\363n");
    sub = CreatePopupMenu();
    AppendMenuA(sub, MF_STRING, ID_FPS_60, "60 fps");
    AppendMenuA(sub, MF_STRING, ID_FPS_30, "30 fps");
    check(sub, ID_FPS_60, state_is(state, "fps", "60"));
    check(sub, ID_FPS_30, state_is(state, "fps", "30"));
    AppendMenuA(m, MF_POPUP, (UINT_PTR) sub, "Fotogramas por segundo");
    sub = CreatePopupMenu();
    AppendMenuA(sub, MF_STRING, ID_CODEC_H264, "H.264 (menor latencia)");
    AppendMenuA(sub, MF_STRING, ID_CODEC_H265, "H.265 (mas calidad por bit)");
    check(sub, ID_CODEC_H264, state_is(state, "codec", "h264"));
    check(sub, ID_CODEC_H265, state_is(state, "codec", "h265"));
    AppendMenuA(m, MF_POPUP, (UINT_PTR) sub, "C\363dec de v\355deo");
    sub = CreatePopupMenu();
    AppendMenuA(sub, MF_STRING, ID_BITRATE_8, "8 Mbps");
    AppendMenuA(sub, MF_STRING, ID_BITRATE_12, "12 Mbps (recomendado)");
    AppendMenuA(sub, MF_STRING, ID_BITRATE_16, "16 Mbps");
    check(sub, ID_BITRATE_8, state_is(state, "bitrate", "8"));
    check(sub, ID_BITRATE_12, state_is(state, "bitrate", "12"));
    check(sub, ID_BITRATE_16, state_is(state, "bitrate", "16"));
    AppendMenuA(m, MF_POPUP, (UINT_PTR) sub, "Bitrate de v\355deo");
    return m;
}

static HMENU
build_audio_menu(const char *state) {
    HMENU m = CreatePopupMenu();
    HMENU sub = CreatePopupMenu();
    AppendMenuA(sub, MF_STRING, ID_AUDIO_MIRROR, "Espejo a la PC (recomendado)");
    AppendMenuA(sub, MF_STRING, ID_AUDIO_DUP, "Tambi\351n en el tel\351fono");
    AppendMenuA(sub, MF_STRING, ID_AUDIO_NONE, "Sin audio");
    check(sub, ID_AUDIO_MIRROR, state_is(state, "audio", "mirror"));
    check(sub, ID_AUDIO_DUP, state_is(state, "audio", "dup"));
    check(sub, ID_AUDIO_NONE, state_is(state, "audio", "none"));
    AppendMenuA(m, MF_POPUP, (UINT_PTR) sub, "Modo de audio");
    sub = CreatePopupMenu();
    AppendMenuA(sub, MF_STRING, ID_ACODEC_OPUS, "Opus");
    AppendMenuA(sub, MF_STRING, ID_ACODEC_AAC, "AAC");
    check(sub, ID_ACODEC_OPUS, state_is(state, "acodec", "opus"));
    check(sub, ID_ACODEC_AAC, state_is(state, "acodec", "aac"));
    AppendMenuA(m, MF_POPUP, (UINT_PTR) sub, "C\363dec de audio");
    return m;
}

static HMENU
build_window_menu(const char *state) {
    HMENU m = CreatePopupMenu();
    AppendMenuA(m, MF_STRING, ID_FULLSCREEN, "Pantalla completa");
    AppendMenuA(m, MF_STRING, ID_ALWAYSONTOP, "Siempre encima");
    AppendMenuA(m, MF_STRING, ID_BORDERLESS, "Sin bordes");
    AppendMenuA(m, MF_STRING, ID_TURNSCREENOFF, "Apagar pantalla del tel\351fono");
    AppendMenuA(m, MF_STRING, ID_STAYAWAKE, "Mantener despierto");
    check(m, ID_FULLSCREEN, state_is(state, "fs", "1"));
    check(m, ID_ALWAYSONTOP, state_is(state, "ontop", "1"));
    check(m, ID_BORDERLESS, state_is(state, "borderless", "1"));
    check(m, ID_TURNSCREENOFF, state_is(state, "screenoff", "1"));
    check(m, ID_STAYAWAKE, state_is(state, "awake", "1"));
    return m;
}

static HMENU
build_conn_menu(const char *state) {
    HMENU m = CreatePopupMenu();
    AppendMenuA(m, MF_STRING, ID_CONN_USB, "Por USB (recomendado)");
    AppendMenuA(m, MF_STRING, ID_CONN_WIFI, "Por WiFi (TCP/IP)");
    AppendMenuA(m, MF_SEPARATOR, 0, NULL);
    AppendMenuA(m, MF_STRING, ID_CONN_WIFI_IP, "Configurar IP WiFi...");
    AppendMenuA(m, MF_STRING, ID_CONN_FIND, "Buscar dispositivo");
    check(m, ID_CONN_USB, state_is(state, "wifi", "0"));
    check(m, ID_CONN_WIFI, state_is(state, "wifi", "1"));
    EnableMenuItem(m, ID_CONN_WIFI_IP, MF_BYCOMMAND |
                   (state_is(state, "wifi", "1") ? MF_ENABLED : MF_GRAYED));
    return m;
}

static HMENU
build_control_menu(const char *state) {
    HMENU m = CreatePopupMenu();
    AppendMenuA(m, MF_STRING, ID_READONLY, "Solo lectura (sin control)");
    check(m, ID_READONLY, state_is(state, "readonly", "1"));
    return m;
}

static HMENU
build_record_menu(const char *state) {
    HMENU m = CreatePopupMenu();
    AppendMenuA(m, MF_STRING, ID_RECORD, "Grabar sesi\363n en MP4");
    check(m, ID_RECORD, state_is(state, "record", "1"));
    return m;
}

static HMENU
build_menu(const char *state) {
    HMENU bar = CreateMenu();
    if (!bar) {
        return NULL;
    }
    AppendMenuA(bar, MF_POPUP, (UINT_PTR) build_video_menu(state), "V\355deo");
    AppendMenuA(bar, MF_POPUP, (UINT_PTR) build_audio_menu(state), "Audio");
    AppendMenuA(bar, MF_POPUP, (UINT_PTR) build_window_menu(state), "Ventana");
    AppendMenuA(bar, MF_POPUP, (UINT_PTR) build_conn_menu(state), "Conexi\363n");
    AppendMenuA(bar, MF_POPUP, (UINT_PTR) build_control_menu(state), "Control");
    AppendMenuA(bar, MF_POPUP, (UINT_PTR) build_record_menu(state), "Grabar");
    AppendMenuA(bar, MF_STRING, ID_STOP, "Detener espejo");
    AppendMenuA(bar, MF_STRING, ID_SHOW_CONFIG, "Configuraci\363n");
    return bar;
}

// Windows message hook, run by SDL before TranslateMessage() on the main
// thread. Forward our menu commands to the configurator and drop them
// (return false); let every other message continue (return true).
static bool SDLCALL
win_msg_hook(void *userdata, MSG *msg) {
    (void) userdata;
    if (msg->message == WM_COMMAND && HIWORD(msg->wParam) == 0) {
        UINT id = LOWORD(msg->wParam);
        if (id >= ID_START && id <= ID_SHOW_CONFIG) {
            if (g_config_hwnd && g_msg_menu_cmd) {
                PostMessageA(g_config_hwnd, g_msg_menu_cmd, (WPARAM) id, 0);
            }
            return false;
        }
    }
    return true;
}

bool
sc_pantalla_menu_install(SDL_Window *window) {
    char *hwnd_str = sc_get_env("PANTALLA_ESPEJO_HWND");
    if (!hwnd_str || !hwnd_str[0]) {
        free(hwnd_str);
        return false;
    }
    g_config_hwnd = (HWND) (uintptr_t) strtoull(hwnd_str, NULL, 10);
    free(hwnd_str);
    if (!g_config_hwnd) {
        return false;
    }

    SDL_PropertiesID props = SDL_GetWindowProperties(window);
    HWND hwnd = (HWND) SDL_GetPointerProperty(props,
                                             SDL_PROP_WINDOW_WIN32_HWND_POINTER,
                                             NULL);
    if (!hwnd) {
        LOGW("Could not get mirror window handle for the menu");
        return false;
    }
    g_hwnd = hwnd;

    char *state = sc_get_env("PANTALLA_ESPEJO_STATE");
    g_menu = build_menu(state);
    free(state);
    if (!g_menu) {
        LOGW("Could not build the mirror window menu");
        return false;
    }

    SetMenu(g_hwnd, g_menu);
    g_menu_visible = true;
    g_msg_menu_cmd = RegisterWindowMessageA(PE_MENU_MSG);
    SDL_SetWindowsMessageHook(win_msg_hook, NULL);
    LOGI("Integrated menu installed on the mirror window");
    return true;
}

void
sc_pantalla_menu_set_visible(bool visible) {
    if (!g_hwnd || !g_menu) {
        return;
    }
    if (visible && !g_menu_visible) {
        SetMenu(g_hwnd, g_menu);
        g_menu_visible = true;
    } else if (!visible && g_menu_visible) {
        SetMenu(g_hwnd, NULL);
        g_menu_visible = false;
    }
}

#endif // _WIN32
