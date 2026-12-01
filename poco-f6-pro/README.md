# Pantalla Espejo 1.2

Versión propia de scrcpy v5.0.1, optimizada para el **POCO F6 Pro** en Windows.
No hay que escribir comandos: haz doble clic en **`Pantalla Espejo.exe`**
y se abre una ventana con barra de menú. Elige las opciones que quieras
y pulsa **Iniciar espejo**: se abre solo la ventana del espejo, sin ninguna
ventana de consola.

> **Gracias a Romain Vimont y al equipo de Genymobile**, que crearon scrcpy.
> Sin su trabajo, esta versión no existiría: Pantalla Espejo es scrcpy con
> una app propia encima (menú, icono y preset para el POCO F6 Pro).

El título de la ventana muestra el modelo del teléfono conectado, por
ejemplo **Pantalla Espejo - POCO 23113RKC6G**.

## Qué hace por defecto

- **1080p** (1080 × 2400 en vertical / 2400 × 1080 en horizontal), **60 fps**
- Audio del teléfono espejado a la PC (Opus, 128 kbps)
- H.264 a 12 Mbps, decodificación por hardware D3D11VA
- El teléfono no se duerme mientras está conectado (`--stay-awake`)

## Instalación (recomendado)

Ejecuta **`Pantalla Espejo-Setup-1.2.exe`**: instala la app en
`C:\Program Files\Pantalla Espejo`, crea el acceso directo en el menú
Inicio y en el escritorio, y registra el desinstalador en el Panel de
control. Tu configuración (en `%APPDATA%\Pantalla Espejo\`) no se borra
al desinstalar.

También puedes usar el `.exe` único o el ZIP (portátil, sin instalar):
descomprime el ZIP y ejecuta `Pantalla Espejo.exe` desde ahí.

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

Los ajustes se guardan solos en `%APPDATA%\Pantalla Espejo\Pantalla Espejo.ini`
(en tu carpeta de usuario, no junto al `.exe`: con el `.exe` único la carpeta
es temporal y nueva en cada ejecución, así que ahí nada se guardaba),
así que la próxima vez arranca con lo que elegiste. El registro de la ventana
muestra lo que pasa (por ejemplo, si no detecta el teléfono).

## Primera vez y después

La primera vez que abres la app, elige las opciones y pulsa **Iniciar espejo**:
esa configuración queda guardada. A partir de ahí, cada vez que abras la app
el espejo **inicia solo** con lo guardado, sin tener que elegir nada. Al
iniciar el espejo, la ventana de la app **se cierra** y solo queda la ventana
del espejo, con un icono de la app en la bandeja del sistema (junto al reloj).
Cuando el espejo se cierra, la ventana de configuración vuelve a aparecer.
Si prefieres que no inicie solo, quita la marca en **Archivo > Iniciar espejo
automáticamente al abrir**.

## El menú mientras el espejo corre

Con el espejo en marcha la ventana de configuración está cerrada, pero el
menú sigue ahí en dos sitios. El principal: **la barra de menú está
integrada en la propia ventana del espejo** (Vídeo, Audio, Ventana,
Conexión, Control, Grabar, Detener espejo y Configuración), porque esta
versión usa un `scrcpy.exe` compilado desde el código fuente de scrcpy
con el menú dentro (`app/src/pantalla_menu.c`): no es una ventanita
flotante, es parte de la ventana. En pantalla completa el menú se esconde
solo y vuelve al salir. El otro sitio es el **clic derecho en el icono
de la bandeja** (junto al reloj), que muestra el mismo menú. Los cambios
se guardan y se aplican la próxima vez que inicies el espejo. Con doble
clic en el icono vuelve a aparecer la ventana de configuración.

## Uso

### Un solo archivo `.exe` (recomendado)

Descarga **`Pantalla Espejo.exe`** (un solo archivo, ~11 MB) y haz
doble clic. Es autoextraíble: descomprime todo en una carpeta temporal
nueva en cada ejecución (así nunca choca con archivos bloqueados por el
servidor adb de una sesión anterior) y abre la app. No hay que
descomprimir nada a mano y **no se abre ninguna ventana de consola**:
solo la ventana de la app y luego la del espejo. Si algo falla, verás un
cuadro de mensaje con el error.

### ZIP

Descarga **`Pantalla-Espejo-win64.zip`**, descomprímelo en una
carpeta y haz doble clic en `Pantalla Espejo.exe` dentro de la
carpeta `Pantalla Espejo`.

El `.bat` (`Pantalla Espejo.bat`) es el mismo preset de antes en
modo directo, pero siempre abre una ventana de comandos; para no verla,
usa el `.exe`.

## Capturas

![Ventana principal](screenshots/ventana-principal.svg)

![Menú Vídeo](screenshots/menu-video.svg)

![Menú de la bandeja con el espejo en marcha](screenshots/menu-bandeja.svg)

![Menú integrado en la ventana del espejo](screenshots/menu-espejo.svg)

Con el espejo en marcha, las mismas opciones (Vídeo, Audio, Ventana,
Conexión, Control, Grabar, Detener espejo y Configuración) están en la
barra de menú de la propia ventana del espejo: es parte de la ventana,
está siempre visible y no tapa el juego. En pantalla completa se esconde
sola y vuelve al salir.

## Comparación de rendimiento

[Comparación con el scrcpy original](COMPARACION-RENDIMIENTO.md): la
tabla de parámetros (resolución, FPS, bitrate, latencia) y un
[script de benchmark](Benchmark.bat) para medir FPS, CPU y RAM en tu PC.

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

- `Pantalla Espejo.exe` — la app (configurador con menú + icono)
- `PantallaEspejo.ico` / `logo-512.png` — el icono de la app
- `Pantalla Espejo.bat` — preset directo en modo consola
- `scrcpy.exe`, `adb.exe`, `scrcpy-server`, `SDL3.dll` y demás — scrcpy v5.0.1,
  con `scrcpy.exe` compilado desde el código fuente con el menú integrado
  en la ventana del espejo (`app/src/pantalla_menu.c`)
- `scrcpy.png` — icono de la ventana del espejo (el logo de la app)
- `Pantalla Espejo.ini` — se crea al guardar ajustes

## Cómo se construye

- `launcher/PantallaEspejo.c` — la app con la barra de menú
- `app/src/pantalla_menu.c` y `app/src/pantalla_menu.h` — el menú integrado
  en la ventana del espejo (dentro de `scrcpy.exe`); `app/src/screen.c`
  lo instala al crear la ventana y lo esconde en pantalla completa.
  `scrcpy.exe` se compila para Windows con meson + MinGW
  (`release/build_windows.sh`, dependencias SDL/FFmpeg/dav1d/libusb),
  reutilizando el `scrcpy-server` oficial v5.0.1 sin cambios.
- `launcher/PantallaEspejo-SFX.c` — stub autoextraíble del `.exe` único
- `launcher/app.rc` — icono y datos de versión
- `.github/workflows/poco-f6-pro.yml` — build en GitHub Actions (hay que
  añadirlo desde la web de GitHub: la API devuelve 403 en archivos de workflow)

El icono (`assets/PantallaEspejo.ico`) se genera desde el logo
(`assets/logo-512.png`) y no se puede subir por la API de GitHub por ser
binario: va dentro del ZIP/SFX ya compilado en el `.exe`.

## Licencia y agradecimientos

scrcpy es de Romain Vimont y Genymobile, licencia Apache 2.0. Esta versión
es un fork personal sin afiliación con Xiaomi ni Genymobile. Gracias de
nuevo a Romain Vimont y al equipo de Genymobile: sin su trabajo, estos
cambios no existirían.
