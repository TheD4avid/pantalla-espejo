/*
 * PantallaEspejo-SFX.c
 *
 * Self-extracting stub for the POCO F6 Pro build.
 *
 * The single-file PantallaEspejo-F6Pro.exe is built as:
 *   [this stub] + [PantallaEspejo-F6Pro-win64.zip] + [footer]
 * where the footer is: uint64 payload size (little endian) + "F6PROZIP".
 * (See launcher/build_sfx.py, which appends the ZIP and the footer.)
 *
 * On double-click the stub:
 *   1. Reads its own file, finds the appended ZIP by the footer.
 *   2. Writes it to a fresh folder per run under
 *      %TEMP%\PantallaEspejo-F6Pro\<pid>\  (a fixed folder would clash
 *      with files still locked by the adb server of a previous run,
 *      which is what made Expand-Archive fail with PermissionDenied).
 *   3. Extracts it with PowerShell Expand-Archive (built into Windows).
 *   4. Runs PantallaEspejo-F6Pro\PantallaEspejo-F6Pro.exe from there
 *      (the launcher, which starts scrcpy with the F6 Pro preset) and
 *      waits for it to finish.
 *
 * This is a GUI-subsystem program: it shows NO console window, and
 * everything it starts (PowerShell, the launcher) runs with
 * CREATE_NO_WINDOW, so the only window you see is the mirror itself.
 * Errors are reported with a message box.
 *
 * Compile (MinGW-w64 / llvm-mingw):
 *   x86_64-w64-mingw32-gcc -O2 -s -mwindows -o PantallaEspejo-SFX.exe PantallaEspejo-SFX.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAGIC "F6PROZIP"
#define MAGIC_LEN 8
#define TITLE "Pantalla Espejo - POCO F6 Pro"

static void fail(const char *msg) {
    MessageBoxA(NULL, msg, TITLE, MB_OK | MB_ICONERROR);
    exit(1);
}

static void fail2(const char *prefix, const char *detail) {
    char buf[2048];
    snprintf(buf, sizeof(buf), "%s\n%s", prefix, detail);
    fail(buf);
}

/* Best-effort recursive delete of a folder tree. Failures are ignored:
   the adb server of a previous run may still hold adb.exe open. */
static void delete_tree(const char *dir) {
    char pattern[MAX_PATH];
    WIN32_FIND_DATAA fd;
    HANDLE h;

    if (snprintf(pattern, sizeof(pattern), "%s\\*", dir) < 0) {
        return;
    }
    h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        RemoveDirectoryA(dir);
        return;
    }
    do {
        char path[MAX_PATH];
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) {
            continue;
        }
        if (snprintf(path, sizeof(path), "%s\\%s", dir, fd.cFileName) < 0) {
            continue;
        }
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            delete_tree(path);
        } else {
            DeleteFileA(path);
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    RemoveDirectoryA(dir);
}

/* Remove leftover run folders from earlier sessions (best effort). */
static void cleanup_old_runs(const char *base_dir, DWORD current_pid) {
    char pattern[MAX_PATH];
    WIN32_FIND_DATAA fd;
    HANDLE h;

    if (snprintf(pattern, sizeof(pattern), "%s\\*", base_dir) < 0) {
        return;
    }
    h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        char path[MAX_PATH];
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) {
            continue;
        }
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            continue;
        }
        if ((DWORD) atoi(fd.cFileName) == current_pid) {
            continue;
        }
        if (snprintf(path, sizeof(path), "%s\\%s", base_dir, fd.cFileName) < 0) {
            continue;
        }
        delete_tree(path);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

static int run_hidden(const char *cmdline) {
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DWORD code = 0;

    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    /* No console window for anything this stub starts. */
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    memset(&pi, 0, sizeof(pi));

    if (!CreateProcessA(NULL, (char *) cmdline, NULL, NULL, TRUE, CREATE_NO_WINDOW,
                        NULL, NULL, &si, &pi)) {
        return -1;
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return (int) code;
}

int main(void) {
    char exe_path[MAX_PATH];
    char temp_path[MAX_PATH];
    char base_dir[MAX_PATH];
    char work_dir[MAX_PATH];
    char zip_path[MAX_PATH];
    char extract_dir[MAX_PATH];
    char launcher_path[MAX_PATH];
    char cmdline[4096];
    char detail[1024];
    HANDLE h;
    LARGE_INTEGER file_size;
    unsigned char footer[16];
    unsigned long long payload_size = 0;
    DWORD read = 0;
    DWORD pid;
    int i;

    pid = GetCurrentProcessId();

    if (GetModuleFileNameA(NULL, exe_path, sizeof(exe_path)) == 0) {
        fail("No pude saber donde esta este .exe.");
    }

    h = CreateFileA(exe_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        fail("No pude abrir este .exe para leer el paquete.");
    }
    if (!GetFileSizeEx(h, &file_size) || file_size.QuadPart < 16) {
        CloseHandle(h);
        fail("Este .exe no trae el paquete dentro (archivo danado o incompleto).");
    }

    /* Footer: last 16 bytes = uint64 payload size + "F6PROZIP". */
    {
        LARGE_INTEGER off;
        off.QuadPart = file_size.QuadPart - 16;
        if (!SetFilePointerEx(h, off, NULL, FILE_BEGIN) ||
            !ReadFile(h, footer, 16, &read, NULL) || read != 16) {
            CloseHandle(h);
            fail("No pude leer el final de este .exe.");
        }
    }
    if (memcmp(footer + 8, MAGIC, MAGIC_LEN) != 0) {
        CloseHandle(h);
        fail("Este .exe no trae el paquete dentro (falta la marca F6PROZIP).\n"
             "Descarga de nuevo el .exe completo.");
    }
    for (i = 0; i < 8; i++) {
        payload_size |= ((unsigned long long) footer[i]) << (8 * i);
    }
    if (payload_size == 0 || payload_size > (unsigned long long) (file_size.QuadPart - 16)) {
        CloseHandle(h);
        fail("El tamano del paquete dentro del .exe no es valido.");
    }

    if (GetTempPathA(sizeof(temp_path), temp_path) == 0) {
        CloseHandle(h);
        fail("No pude encontrar la carpeta temporal de Windows.");
    }
    if (snprintf(base_dir, sizeof(base_dir), "%sPantallaEspejo-F6Pro", temp_path) < 0 ||
        snprintf(work_dir, sizeof(work_dir), "%s\\%lu", base_dir, (unsigned long) pid) < 0 ||
        snprintf(zip_path, sizeof(zip_path), "%s\\paquete.zip", work_dir) < 0 ||
        snprintf(extract_dir, sizeof(extract_dir), "%s\\extraido", work_dir) < 0 ||
        snprintf(launcher_path, sizeof(launcher_path),
                 "%s\\PantallaEspejo-F6Pro\\PantallaEspejo-F6Pro.exe", extract_dir) < 0) {
        CloseHandle(h);
        fail("Las rutas temporales son demasiado largas.");
    }

    CreateDirectoryA(base_dir, NULL);
    cleanup_old_runs(base_dir, pid);
    CreateDirectoryA(work_dir, NULL);
    CreateDirectoryA(extract_dir, NULL);

    /* Copy the appended ZIP payload out of this exe. */
    {
        HANDLE out = CreateFileA(zip_path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
        LARGE_INTEGER off;
        unsigned char buf[65536];
        unsigned long long remaining = payload_size;
        DWORD n;

        if (out == INVALID_HANDLE_VALUE) {
            CloseHandle(h);
            fail("No pude escribir el paquete en la carpeta temporal.");
        }
        off.QuadPart = file_size.QuadPart - 16 - (LONGLONG) payload_size;
        if (!SetFilePointerEx(h, off, NULL, FILE_BEGIN)) {
            CloseHandle(out);
            CloseHandle(h);
            fail("No pude localizar el paquete dentro del .exe.");
        }
        while (remaining > 0) {
            DWORD want = remaining > sizeof(buf) ? sizeof(buf) : (DWORD) remaining;
            DWORD written = 0;
            if (!ReadFile(h, buf, want, &n, NULL) || n == 0) {
                CloseHandle(out);
                CloseHandle(h);
                fail("No pude leer el paquete dentro del .exe.");
            }
            if (!WriteFile(out, buf, n, &written, NULL) || written != n) {
                CloseHandle(out);
                CloseHandle(h);
                fail("No pude escribir el paquete en la carpeta temporal.");
            }
            remaining -= n;
        }
        CloseHandle(out);
    }
    CloseHandle(h);

    /* Extract with PowerShell (built into Windows, no extra tools). */
    if (snprintf(cmdline, sizeof(cmdline),
                 "powershell -NoProfile -ExecutionPolicy Bypass -Command "
                 "\"Expand-Archive -LiteralPath '%s' -DestinationPath '%s' -Force\"",
                 zip_path, extract_dir) < 0) {
        fail("La linea de comandos de extraccion es demasiado larga.");
    }
    if (run_hidden(cmdline) != 0) {
        fail("No pude descomprimir el paquete. Prueba a ejecutar este .exe "
             "como administrador o usa el ZIP.");
    }

    if (GetFileAttributesA(launcher_path) == INVALID_FILE_ATTRIBUTES) {
        snprintf(detail, sizeof(detail),
                 "Tras descomprimir no encontre:\n%s\n\nEl paquete esta incompleto. "
                 "Descarga de nuevo el .exe.", launcher_path);
        fail(detail);
    }

    if (snprintf(cmdline, sizeof(cmdline), "\"%s\"", launcher_path) < 0) {
        fail("La ruta del lanzador es demasiado larga.");
    }
    {
        int code = run_hidden(cmdline);
        if (code != 0) {
            snprintf(detail, sizeof(detail),
                     "El espejo termino con codigo %d.\n\n"
                     "Revisa que el POCO F6 Pro este conectado por USB, con la\n"
                     "depuracion USB activada y la pantalla desbloqueada.", code);
            fail(detail);
        }
    }
    return 0;
}
