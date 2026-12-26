\
@echo off
setlocal
cmake -S . -B build -A x64
if errorlevel 1 goto error
cmake --build build --config Release
if errorlevel 1 goto error
echo.
echo Build finished. EXE: build\Release\NeonSnake.exe
echo Copy the SFML 2.x DLL files beside the EXE before running it.
pause
exit /b 0
:error
echo.
echo Build failed. Check that Visual Studio C++ Build Tools, CMake and SFML 2.x are installed.
pause
exit /b 1
