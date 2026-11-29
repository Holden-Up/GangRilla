@echo off
rem Builds the game for sharing and creates out\GangRilla.zip. Double-click to run.
setlocal
cd /d "%~dp0" || goto fail
set "NAME=GangRilla"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -property installationPath`) do set "VS=%%i"
if not defined VS (
	echo Visual Studio with the C++ tools was not found.
	goto fail
)
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || goto fail
set "CM=%VS%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
set "NJ=%VS%\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"

rem MultiThreaded = the C++ runtime is built into the exe, so players install nothing.
"%CM%" -S . -B out\build\release -G Ninja -DCMAKE_MAKE_PROGRAM="%NJ%" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded -DSHIP_GAME=ON || goto fail
"%CM%" --build out\build\release || goto fail

if exist "out\dist\%NAME%" rmdir /s /q "out\dist\%NAME%"
mkdir "out\dist\%NAME%\resources" || goto fail
copy /y "out\build\release\mygame.exe" "out\dist\%NAME%\%NAME%.exe" >nul || goto fail
xcopy /e /i /q /y resources "out\dist\%NAME%\resources" >nul || goto fail
powershell -NoProfile -Command "$ErrorActionPreference='Stop'; Compress-Archive -Path 'out\dist\%NAME%' -DestinationPath 'out\%NAME%.zip' -Force" || goto fail

echo.
echo Done: %~dp0out\%NAME%.zip
pause
exit /b 0

:fail
echo.
echo Packaging failed.
pause
exit /b 1
