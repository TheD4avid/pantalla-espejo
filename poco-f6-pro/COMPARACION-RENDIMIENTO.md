# Comparación de rendimiento: scrcpy original vs Pantalla Espejo

> Fuentes: valores por defecto de scrcpy v5.0.1 en su documentación oficial
> ([video.md](https://github.com/Genymobile/scrcpy/blob/v5.0.1/doc/video.md) y
> [audio.md](https://github.com/Genymobile/scrcpy/blob/v5.0.1/doc/audio.md)),
> y el preset de Pantalla Espejo 1.1. Los números de FPS, CPU y RAM reales
> dependen de tu PC, tu teléfono y la escena: al final está el benchmark
> ([Benchmark.bat](Benchmark.bat)) para medirlos en tu equipo.

## La respuesta corta

El motor es **el mismo**: Pantalla Espejo usa el mismo `scrcpy.exe` oficial
v5.0.1 (mismo binario, mismo servidor en el teléfono). No hay un motor "más
rápido": lo que cambia es la **configuración**.

Pantalla Espejo está optimizada para jugar a 1080p60 en el POCO F6 Pro:
menos trabajo para el teléfono y para la PC, y mejor calidad por píxel, a
cambio de 50 ms más de latencia de vídeo y menos nitidez máxima que la
resolución nativa del teléfono.

## Tabla: valores por defecto

| Parámetro | scrcpy original (por defecto) | Pantalla Espejo (preset) |
| --- | --- | --- |
| Resolución | Nativa del teléfono: **1440 × 3200** (4,6 Mpx) | **1080 × 2400** (2,6 Mpx) |
| FPS | Sin límite (hasta **120** en pantalla de 120 Hz) | Tope de **60** |
| Bitrate de vídeo | 8 Mbps | 12 Mbps |
| Calidad por píxel (a 60 fps) | 0,029 bits/px/fotograma | 0,077 bits/px/fotograma (**2,7×**) |
| Códec de vídeo | H.264 | H.264 (H.265 opcional en el menú) |
| Decodificación en la PC | Hardware automática (d3d11va en Windows) | d3d11va explícito (lo mismo) |
| Búfer de vídeo | 0 ms | 50 ms |
| Búfer de audio | 50 ms | 50 ms (lo mismo) |
| Audio | Opus 128 kbps, solo en la PC | Opus 128 kbps, solo en la PC (lo mismo) |
| Pantalla del teléfono | Se puede dormir | No se duerme (`--stay-awake`) |
| Motor | scrcpy.exe oficial v5.0.1 | El **mismo** scrcpy.exe oficial v5.0.1 |
| Arranque | Directo | +~1 s de extracción (solo el `.exe` único) |
| App extra | Ninguna (línea de comandos) | Configurador Win32 de ~150 KB, 0 % CPU |

## Qué significa cada diferencia

**Resolución: el original es más nítido, pero cuesta mucho más.**
El original espeja a 1440 × 3200: 4,6 millones de píxeles por fotograma.
Pantalla Espejo baja a 1080 × 2400: 2,6 millones, un **44 % menos de
píxeles** que codificar en el teléfono, mandar por USB y decodificar en
la PC. La pantalla del POCO F6 Pro es 1440 × 3200, así que el original se
ve más nítido; Pantalla Espejo se ve a 1080p real, que es lo que la
mayoría de monitores muestran de todos modos.

**FPS: el original puede llegar a 120, Pantalla Espejo lo topa en 60.**
Sin límite, en un juego o una animación el original genera hasta 120
fotogramas por segundo (la pantalla del teléfono es de 120 Hz): el doble
de trabajo para el codificador del teléfono y para la PC. El tope de 60
de Pantalla Espejo corta ese trabajo a la mitad. Si tu monitor es de
60 Hz, esos 120 fps ni se ven. Ojo: scrcpy solo genera fotogramas cuando
cambia la pantalla, así que en una pantalla quieta los dos dan 0 fps
iguales.

**Bitrate: Pantalla Espejo tiene 2,7× más calidad por píxel.**
El original reparte 8 Mbps entre 4,6 Mpx; Pantalla Espejo reparte
12 Mbps entre 2,6 Mpx. Aunque el total de datos es mayor (12 vs 8 Mbps),
cada píxel recibe 2,7 veces más información, así que se ve menos
compresión y menos artefactos. El USB 2.0 del teléfono (480 Mbps) no es
cuello de botella en ninguno de los dos.

**Latencia: el original gana por 50 ms.**
El original no usa búfer de vídeo (0 ms, la mínima latencia posible).
Pantalla Espejo añade 50 ms de búfer para que la imagen no se entrecorte
cuando hay tirones; la propia documentación de scrcpy recomienda
búfer para una reproducción más fluida. El búfer de audio es de 50 ms
en los dos.

**Decodificación y audio: iguales.**
En Windows los dos usan decodificación por hardware D3D11VA (el
original la elige solo, Pantalla Espejo la pide explícita). El audio es
Opus a 128 kbps, solo en la PC, en los dos.

**La app no pesa nada.**
El configurador es un proceso Win32 de ~150 KB que pasa el tiempo
durmiendo: mientras el espejo corre solo está la ventana oculta, el
icono de la bandeja y un temporizador de 200 ms para la barra del espejo.
Su consumo no es medible frente a scrcpy. El `.exe` único tarda ~1 s
más en arrancar porque se autoextrae; el ZIP y el instalador no tienen
ese coste.

## Cuándo gana cada uno

- **Pantalla Espejo** gana para jugar y para el uso diario a 1080p60:
  menos carga para el teléfono y la PC, mejor calidad visible y sin
  tirones.
- **El original** gana si quieres la máxima nitidez (1440p nativa) o la
  mínima latencia (sin búfer de vídeo). En el menú de Pantalla Espejo
  puedes elegir 1440p nativa; el tope de FPS es 60, sin opción de
  quitarlo (para 120 fps sin tope, usa el scrcpy original).

## Medición real en tu PC

La tabla de arriba es teoría con los valores oficiales. Para medirlo de
verdad, usa [Benchmark.bat](Benchmark.bat):

1. Copia `Benchmark.bat` en la carpeta donde está `scrcpy.exe` (la del
   ZIP descomprimido o `C:\Program Files\Pantalla Espejo`) y ejecútalo.
2. Cierra Pantalla Espejo antes: el benchmark arranca su propio scrcpy.
3. Dura unos 2 minutos: 60 segundos con el scrcpy original y 60 con el
   preset de Pantalla Espejo. **Usa la misma escena en las dos pruebas**
   (el mismo juego, el mismo vídeo).
4. Al terminar deja en el Escritorio `benchmark-pantalla-espejo-resumen.txt`
   con FPS promedio, CPU y RAM de cada uno, más los dos registros
   completos.

Mándame ese resumen y te digo con números cuál rinde mejor en tu equipo.
