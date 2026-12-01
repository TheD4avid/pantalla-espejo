@echo off
REM Benchmark: scrcpy original vs Pantalla Espejo (POCO F6 Pro)
REM Copia este archivo en la carpeta donde esta scrcpy.exe y ejecuatalo.
REM Dura unos 2 minutos. Deja el resumen en el Escritorio.
REM
REM Mide 60 segundos por prueba: FPS promedio (con --print-fps), CPU total
REM de scrcpy.exe y RAM maxima. Usa LA MISMA escena en las dos pruebas
REM (el mismo juego, el mismo video) para que la comparacion sea justa.
REM
REM Nota: este archivo usa solo caracteres ASCII para que funcione en
REM cualquier consola de Windows.

setlocal EnableDelayedExpansion
set "DIR=%~dp0"
set "ESCRITORIO=%USERPROFILE%\Desktop"
set "LOG_A=%ESCRITORIO%\benchmark-original.txt"
set "LOG_B=%ESCRITORIO%\benchmark-pantalla-espejo.txt"
set "RESUMEN=%ESCRITORIO%\benchmark-pantalla-espejo-resumen.txt"

if not exist "%DIR%scrcpy.exe" (
  echo No encontre scrcpy.exe en %DIR%
  echo Copia este archivo a la carpeta donde esta scrcpy.exe y vuelve a ejecutarlo.
  pause
  exit /b 1
)
tasklist /fi "imagename eq scrcpy.exe" 2>nul | find /i "scrcpy.exe" >nul
if %ERRORLEVEL%==0 (
  echo Cierra Pantalla Espejo o cualquier scrcpy en marcha antes del benchmark.
  pause
  exit /b 1
)

echo ============================================
echo  Benchmark: scrcpy original vs Pantalla Espejo
echo ============================================
echo.
echo  Conecta el POCO F6 Pro por USB, con la depuracion USB activada
echo  y la pantalla desbloqueada. En cada prueba usa LA MISMA escena
echo  durante 60 segundos (por ejemplo, el mismo juego).
echo.
pause

echo.
echo Prueba A: scrcpy original (valores por defecto)...
echo Tienes 10 segundos para dejar la escena lista.
timeout /t 10 /nobreak >nul
call :medir "scrcpy.exe --print-fps --window-title=Benchmark-original" "%LOG_A%" "A"

echo.
echo Prueba B: Pantalla Espejo (preset 1080p, 60 fps, H.264, 12 Mbps)...
echo Tienes 10 segundos para dejar LA MISMA escena lista.
timeout /t 10 /nobreak >nul
call :medir "scrcpy.exe --video-codec=h264 --max-size=2400 --max-fps=60 --video-bit-rate=12M --audio-codec=opus --audio-bit-rate=128K --video-buffer=50 --audio-buffer=50 --hwdec=d3d11va --stay-awake --select-usb --print-fps --window-title=Benchmark-pantalla-espejo" "%LOG_B%" "B"

echo.
echo Calculando el resumen...
set "PS1=%TEMP%\benchmark-resumen.ps1"
> "%PS1%" echo $ErrorActionPreference = 'SilentlyContinue'
>> "%PS1%" echo function Get-Fps($path) {
>> "%PS1%" echo   $text = [System.IO.File]::ReadAllText($path)
>> "%PS1%" echo   $m = [regex]::Matches($text, 'FPS:\s*([0-9]+(\.[0-9]+)?)')
>> "%PS1%" echo   $sum = 0
>> "%PS1%" echo   $n = 0
>> "%PS1%" echo   foreach ($x in $m) { $sum = $sum + [double]$x.Groups[1].Value; $n = $n + 1 }
>> "%PS1%" echo   if ($n -eq 0) { return 0 }
>> "%PS1%" echo   return [math]::Round($sum / $n, 1)
>> "%PS1%" echo }
>> "%PS1%" echo function Get-Val($path, $name) {
>> "%PS1%" echo   $text = [System.IO.File]::ReadAllText($path)
>> "%PS1%" echo   $m = [regex]::Matches($text, '\[BENCH\] ' + $name + '=([0-9.]+)')
>> "%PS1%" echo   if ($m.Count -eq 0) { return 0 }
>> "%PS1%" echo   return [double]$m[$m.Count - 1].Groups[1].Value
>> "%PS1%" echo }
>> "%PS1%" echo $fpsA = Get-Fps $env:LOG_A
>> "%PS1%" echo $fpsB = Get-Fps $env:LOG_B
>> "%PS1%" echo $cpuA = Get-Val $env:LOG_A 'CPU_INI'
>> "%PS1%" echo $cpuA2 = Get-Val $env:LOG_A 'CPU_FIN'
>> "%PS1%" echo $cpuB = Get-Val $env:LOG_B 'CPU_INI'
>> "%PS1%" echo $cpuB2 = Get-Val $env:LOG_B 'CPU_FIN'
>> "%PS1%" echo $ramA = Get-Val $env:LOG_A 'RAM_MB'
>> "%PS1%" echo $ramB = Get-Val $env:LOG_B 'RAM_MB'
>> "%PS1%" echo $pctA = [math]::Round(($cpuA2 - $cpuA) / 60 * 100, 0)
>> "%PS1%" echo $pctB = [math]::Round(($cpuB2 - $cpuB) / 60 * 100, 0)
>> "%PS1%" echo $out = @()
>> "%PS1%" echo $out += 'Benchmark: scrcpy original vs Pantalla Espejo (60 s por prueba)'
>> "%PS1%" echo $out += ''
>> "%PS1%" echo $out += 'FPS promedio:  original ' + $fpsA + '  |  Pantalla Espejo ' + $fpsB
>> "%PS1%" echo $out += 'CPU scrcpy:    original ' + $pctA + '% de un nucleo  |  Pantalla Espejo ' + $pctB + '% de un nucleo'
>> "%PS1%" echo $out += 'RAM maxima:    original ' + $ramA + ' MB  |  Pantalla Espejo ' + $ramB + ' MB'
>> "%PS1%" echo $out += ''
>> "%PS1%" echo $out += 'Registros completos: benchmark-original.txt y benchmark-pantalla-espejo.txt'
>> "%PS1%" echo [System.IO.File]::WriteAllLines($env:RESUMEN, $out)
>> "%PS1%" echo Get-Content $env:RESUMEN
powershell -NoProfile -ExecutionPolicy Bypass -File "%PS1%"
echo.
echo Resumen guardado en %RESUMEN%
pause
exit /b 0

:medir
set "ARGS=%~1"
set "LOG=%~2"
set "LETRA=%~3"
del "%LOG%" 2>nul
echo [BENCH] Inicio: %DATE% %TIME% > "%LOG%"
start "" /b cmd /c ""%DIR%scrcpy.exe" %ARGS% >> "%LOG%" 2>&1"
timeout /t 5 /nobreak >nul
for /f %%c in ('powershell -NoProfile -Command "$p = Get-Process scrcpy -ErrorAction SilentlyContinue; if ($p) { [math]::Round($p.CPU.TotalSeconds, 1) } else { 0 }"') do set "CPU_INI=%%c"
for /f %%r in ('powershell -NoProfile -Command "$p = Get-Process scrcpy -ErrorAction SilentlyContinue; if ($p) { [int]($p.PeakWorkingSet64 / 1MB) } else { 0 }"') do set "RAM_INI=%%r"
echo Midiendo 60 segundos... usa el telefono igual que en la otra prueba.
timeout /t 60 /nobreak >nul
for /f %%c in ('powershell -NoProfile -Command "$p = Get-Process scrcpy -ErrorAction SilentlyContinue; if ($p) { [math]::Round($p.CPU.TotalSeconds, 1) } else { 0 }"') do set "CPU_FIN=%%c"
for /f %%r in ('powershell -NoProfile -Command "$p = Get-Process scrcpy -ErrorAction SilentlyContinue; if ($p) { [int]($p.PeakWorkingSet64 / 1MB) } else { 0 }"') do set "RAM_FIN=%%r"
taskkill /f /im scrcpy.exe >nul 2>&1
timeout /t 2 /nobreak >nul
echo [BENCH] CPU_INI=!CPU_INI! >> "%LOG%"
echo [BENCH] CPU_FIN=!CPU_FIN! >> "%LOG%"
echo [BENCH] RAM_MB=!RAM_FIN! >> "%LOG%"
echo Prueba %LETRA% terminada.
exit /b 0
