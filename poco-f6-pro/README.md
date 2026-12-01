# Pantalla Espejo — POCO F6 Pro

Versión propia de scrcpy v5.0.1, optimizada para el **POCO F6 Pro** en Windows.
No hay que escribir comandos: haz doble clic en **`PantallaEspejo-F6Pro.exe`**
y se abre solo la ventana del espejo, sin ninguna ventana de consola.

## Qué hace el preset

| Ajuste | Valor | Por qué |
| --- | --- | --- |
| Resolución | **1080p** | `--max-size=2400` |
| Fotogramas | **60 fps máximo** | `--max-fps=60` |
| Vídeo | H.264, 12 Mbps | El de menor latencia; el Snapdragon 8 Gen 2 lo codifica por hardware |
| Audio | Opus, 128 kbps, espejo a la PC | Audio del teléfono suena en la PC |
| Decodificación en PC | D3D11VA por hardware | `--hwdec=d3d11va` (Windows) |
| Búfer vídeo/audio | 50 ms | Suaviza tirones sin añadir latencia notable |
| Pantalla | No se duerme mientras espeja | `--stay-awake` |

Comando exacto que lanza el `.exe` (y el `.bat` de respaldo):

```bat
scrcpy.exe --video-codec=h264 --max-size=2400 --max-fps=60 --video-bit-rate=12M --audio-codec=opus --audio-bit-rate=128K --video-buffer=50 --audio-buffer=50 --hwdec=d3d11va --stay-awake --window-title="Pantalla Espejo - POCO F6 Pro (1080p60)" --pause-on-exit=if-error
```

### Por qué `--max-size=2400` y no 1920

El F6 Pro tiene pantalla nativa de **1440 × 3200**. `--max-size` limita el
lado largo, así que:

- `--max-size=1920` daría 864 × 1920, **no** es 1080p.
- `--max-size=2400` da **1080 × 2400** en vertical y **2400 × 1080** en
  horizontal. Eso sí es 1080p: 1080 píxeles en el lado corto.

### Sobre los "60 fps fijos"

`--max-fps=60` pone el **techo** en 60 fps. scrcpy solo genera un fotograma
nuevo cuando cambia el contenido de la pantalla: un vídeo a 24 fps se verá
a 24 fps y una pantalla quieta a casi 0 fps. No se puede forzar al
codificador a emitir 60 fotogramas por segundo de una imagen estática, y
eso es lo correcto: así no se gasta ancho de banda ni batería en nada.

### Por qué H.264 y 12 Mbps

El F6 Pro usa USB-C 2.0 (480 Mbps teóricos, ~300 Mbps reales), así que
12 Mbps van sobrados por USB y también por WiFi 7. H.265 daría un poco
más de calidad por megabit, pero con más latencia; para jugar o controlar
en directo, H.264 es la mejor opción. Si un juego va muy rápido y ves
artefactos, el bitrate es lo primero que se puede subir, no la resolución.

## El teléfono

- **POCO F6 Pro**: Snapdragon 8 Gen 2, Adreno 740, pantalla AMOLED
  1440 × 3200 a 120 Hz, Android 14 con HyperOS (audio espejo requiere
  Android 11+, y funciona sin trucos desde Android 12).
- **USB-C 2.0**, WiFi 7, sin salida de vídeo por USB-C: por eso el espejo
  se hace por software, con scrcpy, y no con un cable HDMI.

## Primera vez: preparar el teléfono

1. En el teléfono: **Ajustes → Acerca del teléfono** y toca 7 veces
   **Versión de HyperOS** hasta activar las opciones de desarrollador.
2. **Ajustes → Ajustes adicionales → Opciones de desarrollador** y activa:
   - **Depuración USB**
   - **Depuración USB (ajustes de seguridad)** — sin esto, el teclado y
     el mouse de la PC no podrán controlar el teléfono (en Xiaomi es un
     ajuste aparte del de depuración USB).
3. Conecta el teléfono a la PC por USB, desbloquéalo y acepta
   **"Permitir depuración USB"** marcando "Permitir siempre desde este
   equipo".
4. Si Windows no reconoce el teléfono, instala los drivers USB de Xiaomi
   / Android y prueba otro cable (muchos cables solo cargan).

## Uso

### Un solo archivo `.exe` (recomendado)

Descarga **`PantallaEspejo-F6Pro.exe`** (un solo archivo, ~11 MB) y haz
doble clic. Es autoextraíble: descomprime todo en una carpeta temporal
nueva en cada ejecución (así nunca choca con archivos bloqueados por el
servidor adb de una sesión anterior) y arranca el espejo solo. No hay que
descomprimir nada a mano y **no se abre ninguna ventana de consola**:
solo la ventana del espejo. Si algo falla, verás un cuadro de mensaje
con el error.

### Desde el ZIP

1. Descomprime el ZIP en una carpeta (por ejemplo, `C:\PantallaEspejo`).
2. Conecta el F6 Pro por USB, desbloqueado.
3. Haz doble clic en **`PantallaEspejo-F6Pro.exe`** (el lanzador de dentro
   del ZIP).
4. Se abre la ventana del espejo a 1080p y 60 fps, con el audio en la PC.

No muevas solo el `.exe` del ZIP a otra carpeta: necesita a su lado `scrcpy.exe`,
`adb.exe`, las DLL y el servidor (`scrcpy-server`). El `.exe` es el
lanzador; todo el programa vive en su carpeta.

### Variantes incluidas

- **`PantallaEspejo-F6Pro-AudioDup.exe` / `.bat`**: igual, pero el audio
  suena **también en el teléfono** (`--audio-dup`). Requiere Android 13+,
  y algunas apps pueden negarse a ser capturadas con esa fuente. Si una
  app se escucha en el teléfono pero no en la PC con esta variante, usa
  el lanzador normal.
- **`PantallaEspejo-F6Pro.bat`**: el mismo preset en texto, por si
  Windows SmartScreen te bloquea el `.exe` sin firmar. Es un archivo de
  texto: puedes abrirlo y ver exactamente qué comando ejecuta.

### Por WiFi (sin cable)

Con el teléfono ya conectado una vez por USB:

```bat
adb tcpip 5555
adb connect 192.168.1.XX:5555
```

Desconecta el USB y lanza el `.exe` normal. El preset es el mismo; por
WiFi habrá algo más de latencia que por USB.

## Si algo falla

- **No aparece nada / "device not found"**: revisa el cable, que la
  depuración USB esté activa y que aceptaste el permiso en el teléfono.
  Prueba `adb devices` en la terminal: debe listar el teléfono como
  `device`, no como `unauthorized`.
- **Se ve pero no responde al teclado/mouse**: falta activar
  "Depuración USB (ajustes de seguridad)" en el teléfono.
- **No se escucha el audio**: el audio espejo necesita Android 11+ y la
  pantalla desbloqueada al arrancar. Sube el volumen en la PC y en el
  reproductor. Si el error es de códec Opus, la variante de emergencia
  sería `--audio-codec=aac`.
- **Se ve a tirones**: por USB, prueba otro puerto/cable. Por WiFi,
  acércate al router o usa 5 GHz. Bajar a `--video-bit-rate=8M` también
  ayuda, pero a 1080p60 el valor de 12M ya es conservador.
- **SmartScreen bloquea el `.exe`**: es normal en un `.exe` sin firmar
  compilado por uno mismo. Usa el `.bat` o pulsa "Más información →
  Ejecutar de todos modos" solo si descargaste el ZIP de este repositorio.

## Archivos de esta versión

- `launcher/PantallaEspejo-F6Pro.c` — código fuente del lanzador `.exe`.
- `launcher/PantallaEspejo-SFX.c` — código fuente del `.exe` único
  autoextraíble (el stub que descomprime el ZIP con PowerShell y arranca
  el lanzador).
- `launcher/build_sfx.py` — une stub + ZIP + pie para construir el
  `.exe` único: `python3 launcher/build_sfx.py stub.exe paquete.zip salida.exe`.
- `.github/workflows/poco-f6-pro.yml` — compilación automática en
  GitHub Actions (compila scrcpy para Windows 64 bits, el lanzador con
  MinGW y el ZIP). **Nota:** GitHub no permite subir archivos de
  workflow por API, así que este archivo hay que añadirlo desde la web
  de GitHub (Add file → Create new file en la rama `poco-f6-pro`).

Basado en scrcpy v5.0.1 (Genymobile), licencia Apache 2.0. Ver `LICENSE`.
