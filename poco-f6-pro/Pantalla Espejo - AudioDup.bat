@echo off
REM Pantalla Espejo - POCO F6 Pro, con el audio TAMBIEN en el telefono.
REM Igual que el preset normal, pero anade --audio-dup (Android 13+).
REM Ojo: con esta fuente algunas apps pueden no dejarse capturar.
cd /d "%~dp0"
scrcpy.exe --video-codec=h264 --max-size=2400 --max-fps=60 --video-bit-rate=12M --audio-codec=opus --audio-bit-rate=128K --audio-dup --video-buffer=50 --audio-buffer=50 --hwdec=d3d11va --stay-awake --window-title="Pantalla Espejo - POCO F6 Pro (1080p60, audio duplicado)" --pause-on-exit=if-error
