@echo off
setlocal enabledelayedexpansion

echo ===================================================
echo   Building CultSpring Reverb (Release VST3)
echo ===================================================

if exist build (
    echo Cleaning previous build directory...
    rmdir /s /q build
)

echo Configuring CMake with Release build...
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo [ERROR] CMake configuration failed! Make sure CMake and Visual Studio C++ build tools are installed.
    pause
    exit /b 1
)

echo Building VST3 and Standalone...
cmake --build build --config Release
if errorlevel 1 (
    echo [ERROR] Build failed!
    pause
    exit /b 1
)

echo.
echo ===================================================
echo   BUILD SUCCESSFUL!
echo ===================================================
echo VST3 plugin located at:
echo   build\CultSpringReverb_artefacts\Release\VST3\CultSpringReverb.vst3
echo.
echo Standalone App located at:
echo   build\CultSpringReverb_artefacts\Release\Standalone\CultSpringReverb.exe
echo.
echo To install for Ableton / FL Studio / Reaper on Windows:
echo Copy "build\CultSpringReverb_artefacts\Release\VST3\CultSpringReverb.vst3"
echo into: "C:\Program Files\Common Files\VST3\"
echo ===================================================
pause
