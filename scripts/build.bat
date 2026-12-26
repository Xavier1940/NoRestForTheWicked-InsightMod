@echo off
chcp 65001 >nul
setlocal
cd /d "%~dp0\.."

set "GPP=g++"
set "CSC=C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
set "OUT=dist\build"
if not exist "%OUT%" mkdir "%OUT%"

echo [1/6] Compiling version.dll ...
"%GPP%" -shared -O2 -s -static -static-libgcc -static-libstdc++ src\version_proxy.cpp src\version.def -o "%OUT%\version.dll" -Wl,--enable-stdcall-fixup || goto :err

echo [2/6] Compiling WickedInsightMod.dll ...
"%GPP%" -shared -O2 -s -std=c++17 -static -static-libgcc -static-libstdc++ src\WickedInsightMod.cpp -o "%OUT%\WickedInsightMod.dll" -lws2_32 -luser32 -lgdi32 -lkernel32 || goto :err

echo [3/6] Compiling WickedDifficultyLock.dll ...
"%GPP%" -shared -O2 -s -std=c++17 -static -static-libgcc -static-libstdc++ src\WickedDifficultyLock.cpp -o "%OUT%\WickedDifficultyLock.dll" -luser32 -lkernel32 || goto :err

echo [4/6] Compiling WickedInfiniteLives.dll ...
"%GPP%" -shared -O2 -s -std=c++17 -static -static-libgcc -static-libstdc++ src\WickedInfiniteLives.cpp -o "%OUT%\WickedInfiniteLives.dll" -luser32 -lkernel32 || goto :err

echo [5/6] Compiling WickedTrainerOverlay.exe ...
"%CSC%" /nologo /target:winexe /optimize+ /platform:x64 /r:System.dll /r:System.Drawing.dll /r:System.Windows.Forms.dll /out:"%OUT%\WickedTrainerOverlay.exe" src\WickedTrainerOverlay.cs || goto :err

echo [6/6] Compiling WickedUpdater.exe ...
"%CSC%" /nologo /target:winexe /optimize+ /platform:x64 /r:System.dll /r:System.Drawing.dll /r:System.Windows.Forms.dll /r:System.IO.Compression.dll /r:System.IO.Compression.FileSystem.dll /out:"%OUT%\WickedUpdater.exe" src\WickedUpdater.cs || goto :err

copy /y src\WickedTrainerUI.html "%OUT%\WickedTrainerUI.html" >nul
echo 1.0.0> "%OUT%\version.txt"

echo.
echo [SUCCESS] All binaries built in %OUT%
exit /b 0

:err
echo [FAILED] Build failed with errorlevel %errorlevel%
exit /b 1
