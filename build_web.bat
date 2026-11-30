@echo off
rem Builds the browser version into out\web. Needs the Emscripten SDK to be active in this window
rem (its environment script sets EMSDK). Uses the CMake and Ninja that come with Visual Studio.
setlocal
cd /d "%~dp0" || goto fail

if not defined EMSDK (
	echo The Emscripten SDK is not active: EMSDK is not set.
	goto fail
)
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -property installationPath`) do set "VS=%%i"
if not defined VS (
	echo Visual Studio was not found.
	goto fail
)
set "CM=%VS%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
set "NJ=%VS%\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"

"%CM%" -S . -B out\build\web -G Ninja -DCMAKE_MAKE_PROGRAM="%NJ%" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE="%EMSDK%\upstream\emscripten\cmake\Modules\Platform\Emscripten.cmake" || goto fail
"%CM%" --build out\build\web || goto fail

if exist out\web rmdir /s /q out\web
mkdir out\web || goto fail
for %%f in (index.html index.js index.wasm index.data) do copy /y "out\build\web\%%f" out\web >nul || goto fail

echo.
echo Done: %~dp0out\web
echo To try it, serve that folder over http; opening index.html directly will not work.
pause
exit /b 0

:fail
echo.
echo Web build failed.
pause
exit /b 1
