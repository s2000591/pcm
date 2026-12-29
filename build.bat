@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul || set "PATH=%ProgramFiles%\CMake\bin;%PATH%"
where cmake >nul 2>nul || (
  for /f "usebackq tokens=*" %%V in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do set "PATH=%%V\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;%PATH%"
)
where cmake >nul 2>nul || (echo CMake puuttuu. Asenna Visual Studio C++ CMake tools. & goto error)
cmake -S . -B build -A x64 || goto error
cmake --build build --config Release --parallel 3 || goto error
ctest --test-dir build -C Release --output-on-failure || goto error
start "" "build\Muistikuva_artefacts\Release"
exit /b 0
:error
pause
exit /b 1
