# PantallaEspejo-POCOF6Pro

Versión propia de scrcpy v5.0.1, optimizada para el **POCO F6 Pro** en Windows.
No hay que escribir comandos: haz doble clic en **`PantallaEspejo-POCOF6Pro.exe`**
y se abre una ventana con barra de menú. Elige las opciones que quieras
y pulsa **Iniciar espejo**: se abre solo la ventana del espejo, sin ninguna
ventana de consola.

## Qué hace por defecto

- **1080p** (1080 × 2400 en vertical / 2400 × 1080 en horizontal), **60 fps**
- Audio del teléfono espejado a la PC (Opus, 128 kbps)
- H.264 a 12 Mbps, decodificación por hardware D3D11VA
- El teléfono no se duerme mientras está conectado (`--stay-awake`)

## Barra de menú

| Menú | Opciones |
| --- | --- |
| Archivo | Iniciar espejo, Detener espejo, iniciar automáticamente al abrir, Salir |
| Vídeo | Resolución (1080p, 720p, 1440p nativa), FPS (60/30), códec (H.264/H.265), bitrate (8/12/16 Mbps) |
| Audio | Modo (espejo a la PC, también en el teléfono, sin audio), códec (Opus/AAC) |
| Ventana | Pantalla completa, siempre encima, sin bordes, apagar pantalla del teléfono, mantener despierto |
| Conexión | Por USB, por WiFi (TCP/IP, con IP configurable), buscar dispositivo |
| Control | Solo lectura (sin control del teléfono) |
| Grabar | Grabar la sesión en MP4 (se guarda en la carpeta Vídeos) |
| Ayuda | Atajos de teclado, Acerca de |

Los ajustes se guardan solos en `%APPDATA%\PantallaEspejo-POCOF6Pro\PantallaEspejo-POCOF6Pro.ini`
(en tu carpeta de usuario, no junto al `.exe`: con el `.exe` único la carpeta
es temporal y nueva en cada ejecución, así que ahí nada se guardaba),
así que la próxima vez arranca con lo que elegiste. El registro de la ventana
muestra lo que pasa (por ejemplo, si no detecta el teléfono).

## Primera vez y después

La primera vez que abres la app, elige las opciones y pulsa **Iniciar espejo**:
esa configuración queda guardada. A partir de ahí, cada vez que abras la app
el espejo **inicia solo** con lo guardado, sin tener que elegir nada. Al
iniciar el espejo, la ventana de la app **se cierra** y solo queda la ventana
del espejo, con un icono de la app en la bandeja del sistema (junto al reloj)
para volver a abrir la configuración, detener el espejo o salir. Cuando el
espejo se cierra, la ventana de configuración vuelve a aparecer. Si prefieres
que no inicie solo, quita la marca en **Archivo > Iniciar espejo
automáticamente al abrir**.

## Uso

### Un solo archivo `.exe` (recomendado)

Descarga **`PantallaEspejo-POCOF6Pro.exe`** (un solo archivo, ~11 MB) y haz
doble clic. Es autoextraíble: descomprime todo en una carpeta temporal
nueva en cada ejecución (así nunca choca con archivos bloqueados por el
servidor adb de una sesión anterior) y abre la app. No hay que
descomprimir nada a mano y **no se abre ninguna ventana de consola**:
solo la ventana de la app y luego la del espejo. Si algo falla, verás un
cuadro de mensaje con el error.

### ZIP

Descarga **`PantallaEspejo-POCOF6Pro-win64.zip`**, descomprímelo en una
carpeta y haz doble clic en `PantallaEspejo-POCOF6Pro.exe` dentro de la
carpeta `PantallaEspejo-POCOF6Pro`.

El `.bat` (`PantallaEspejo-POCOF6Pro.bat`) es el mismo preset de antes en
modo directo, pero siempre abre una ventana de comandos; para no verla,
usa el `.exe`.

## Capturas

![Ventana principal](screenshots/ventana-principal.svg)

![Menú Vídeo](screenshots/menu-video.svg)

## Antes de conectar

En el POCO F6 Pro activa, en **Opciones de desarrollador**:

1. **Depuración USB**
2. **Depuración USB (ajustes de seguridad)** (necesario para el control por teclado y ratón)

Y desbloquea la pantalla al conectar por primera vez (acepta la huella
del equipo).

## Resolución: por qué 2400 y no 1920

`--max-size` limita el lado **largo** del vídeo, no el corto. La pantalla
del POCO F6 Pro es de 1440 × 3200, así que con `--max-size=1920` el vídeo
saldría de 864 × 1920 (no llega a 1080p). Con `--max-size=2400` sale de
1080 × 2400 en vertical y 2400 × 1080 en horizontal: 1080p real.

## 60 fps: techo, no fijo

scrcpy solo genera fotogramas cuando cambia la pantalla (en un menú quieto
baja a 1 fps, en un juego llega a 60). `--max-fps=60` es el límite máximo;
el teléfono no puede forzarse a 60 fps constantes si la app no redibuja.

## WiFi

En **Conexión > Por WiFi** la app usa `--tcpip=<IP>`: si el teléfono está
conectado por USB, activa el modo TCP/IP solo y se conecta; si ya escucha
en el puerto 5555, se conecta directo. El teléfono y la PC tienen que estar
en la misma red. La IP se guarda en el `.ini`.

## Archivos

- `PantallaEspejo-POCOF6Pro.exe` — la app (configurador con menú + icono)
- `PantallaEspejo-POCOF6Pro.ico` / `logo-512.png` — el icono de la app
- `PantallaEspejo-POCOF6Pro.bat` — preset directo en modo consola
- `scrcpy.exe`, `adb.exe`, `scrcpy-server`, `SDL3.dll` y demás — scrcpy v5.0.1 oficial
- `scrcpy.png` — icono de la ventana del espejo (el logo de la app)
- `PantallaEspejo-POCOF6Pro.ini` — se crea al guardar ajustes

## Cómo se construye

- `launcher/PantallaEspejo-POCOF6Pro.c` — la app con la barra de menú
- `launcher/PantallaEspejo-SFX.c` — stub autoextraíble del `.exe` único
- `launcher/app.rc` — icono y datos de versión
- `launcher/PantallaEspejo-F6Pro.c` — lanzador directo anterior (sin menú)
- `.github/workflows/poco-f6-pro.yml` — build en GitHub Actions (hay que
  añadirlo desde la web de GitHub: la API devuelve 403 en archivos de workflow)

El icono (`assets/PantallaEspejo-POCOF6Pro.ico`) se genera desde el logo
(`assets/logo-512.png`) y no se puede subir por la API de GitHub por ser
binario: va dentro del ZIP/SFX ya compilado en el `.exe`.

## Licencia

scrcpy es de Genymobile, licencia Apache 2.0. Esta versión es un fork
personal sin afiliación con Xiaomi ni Genymobile.
