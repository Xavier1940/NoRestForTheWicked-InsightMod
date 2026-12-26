@echo off
chcp 65001 >nul
cd /d "%~dp0"
if exist "WickedUpdater.exe" (
    start "" "%~dp0WickedUpdater.exe"
) else (
    echo [错误] 当前目录未找到 WickedUpdater.exe！
    echo 请确保已将压缩包内全部文件解压至游戏根目录。
    pause
)
