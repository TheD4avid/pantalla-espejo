/*
 * PantallaEspejo-F6Pro.c
 *
 * Launcher for the POCO F6 Pro build of pantalla-espejo (scrcpy v5.0.1).
 *
 * Double-click PantallaEspejo-F6Pro.exe and it runs the scrcpy.exe that
 * sits next to it, with the F6 Pro preset:
 *   1080p (1080 x 2400 portrait / 2400 x 1080 landscape), 60 fps cap,
 *   H.264, 12 Mbps, Opus audio mirrored to the PC, D3D11VA decoding.
 *
 * This is a GUI-subsystem program: it shows NO console window, and it
 * starts scrcpy with CREATE_NO_WINDOW, so the only window you see is
 * the mirror itself. Errors are reported with a message box.
 *
 * Compile (MinGW-w64 / llvm-mingw, as done in .github/workflows/poco-f6-pro.yml):
 *   x86_64-w64-mingw32-gcc -O2 -s -mwindows -o PantallaEspejo-F6Pro.exe PantallaEspejo-F6Pro.c
 *   x86_64-w64-mingw32-gcc -O2 -s -mwindows -DAUDIO_DUP -o PantallaEspejo-F6Pro-AudioDup.exe PantallaEspejo-F6Pro.c
 *
 * With AUDIO_DUP defined, audio also keeps playing on the phone
 * (--audio-dup, Android 13+; some apps can opt out of capture).
 */

#include <stdio.h>
#include <string.h>
#include <windows.h>

#ifdef AUDIO_DUP
#define PRESET_ARGS \
    " --video-codec=h264 --max-size=2400 --max-fps=60" \
    " --video-bit-rate=12M --audio-codec=opus --audio-bit-rate=128K" \
    " --audio-dup --video-buffer=50 --audio-buffer=50" \
    " --hwdec=d3d11va --stay-awake" \
    " --window-title=\"Pantalla Espejo - POCO F6 Pro (1080p60, audio duplicado)\"" \
    " --pause-on-exit=if-error"
#else
#define PRESET_ARGS \
    " --video-codec=h264 --max-size=2400 --max-fps=60" \
    " --video-bit-rate=12M --audio-codec=opus --audio-bit-rate=128K" \
    " --video-buffer=50 --audio-buffer=50" \
    " --hwdec=d3d11va --stay-awake" \
    " --window-title=\"Pantalla Espejo - POCO F6 Pro (1080p60)\"" \
    " --pause-on-exit=if-error"
#endif

#define TITLE "Pantalla Espejo - POCO F6 Pro"

static void fail(const char *msg) {
    MessageBoxA(NULL, msg, TITLE, MB_OK | MB_ICONERROR);
    exit(1);
}

int main(void) {
    char exe_dir[MAX_PATH];
    char scrcpy_path[MAX_PATH];
    char cmdline[MAX_PATH * 2 + 1024];
    char err[1024];
    char *slash;
    DWORD len;
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DWORD exit_code = 0;

    len = GetModuleFileNameA(NULL, exe_dir, sizeof(exe_dir));
    if (len == 0 || len >= sizeof(exe_dir)) {
        fail("No pude saber donde esta este .exe.");
    }

    slash = strrchr(exe_dir, '\\');
    if (slash != NULL) {
        *slash = '\0';
    }

    if (snprintf(scrcpy_path, sizeof(scrcpy_path), "%s\\scrcpy.exe", exe_dir) < 0) {
        fail("La ruta a scrcpy.exe es demasiado larga.");
    }

    /* scrcpy.exe must be in the same folder as this launcher. */
    if (GetFileAttributesA(scrcpy_path) == INVALID_FILE_ATTRIBUTES) {
        snprintf(err, sizeof(err),
                 "No encontre scrcpy.exe en:\n%s\n\n"
                 "Descomprime el ZIP completo en una carpeta y vuelve a\n"
                 "hacer doble clic en PantallaEspejo-F6Pro.exe desde ahi.\n"
                 "No muevas solo este .exe a otra carpeta.",
                 scrcpy_path);
        fail(err);
    }

    if (snprintf(cmdline, sizeof(cmdline), "\"%s\"%s", scrcpy_path, PRESET_ARGS) < 0) {
        fail("La linea de comandos es demasiado larga.");
    }

    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    /* Hide any console: scrcpy.exe is a console program, so without
       CREATE_NO_WINDOW Windows would open a console window for it. */
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    memset(&pi, 0, sizeof(pi));

    if (!CreateProcessA(NULL, cmdline, NULL, NULL, TRUE, CREATE_NO_WINDOW,
                        NULL, exe_dir, &si, &pi)) {
        snprintf(err, sizeof(err),
                 "No pude iniciar scrcpy.exe (codigo %lu).",
                 (unsigned long) GetLastError());
        fail(err);
    }

    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &exit_code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    if (exit_code != 0) {
        snprintf(err, sizeof(err),
                 "scrcpy termino con codigo %lu.\n\n"
                 "Revisa que el POCO F6 Pro este conectado por USB, con la\n"
                 "depuracion USB activada y la pantalla desbloqueada.",
                 (unsigned long) exit_code);
        fail(err);
    }

    return 0;
}
