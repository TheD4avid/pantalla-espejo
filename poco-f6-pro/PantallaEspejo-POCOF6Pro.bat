@echo off
REM PantallaEspejo-POCOF6Pro - POCO F6 Pro (1080p, 60 fps, audio espejo) por USB
REM Haz doble clic en este archivo. Es el mismo preset que PantallaEspejo-POCOF6Pro.exe.
REM Nota: el .bat siempre abre una ventana de comandos; para no verla, usa el .exe.
cd /d "%~dp0"
scrcpy.exe --video-codec=h264 --max-size=2400 --max-fps=60 --video-bit-rate=12M --audio-codec=opus --audio-bit-rate=128K --video-buffer=50 --audio-buffer=50 --hwdec=d3d11va --stay-awake --window-title="Pantalla Espejo - POCO F6 Pro (1080p60)" --pause-on-exit=if-error
