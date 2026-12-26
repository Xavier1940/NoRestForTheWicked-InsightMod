@echo off
chcp 65001 >nul
cd /d "%~dp0"

echo ==================================================
echo   《恶意不息》联机最高难度锁定 · 一键开关工具
echo ==================================================
echo.

if exist "WickedDifficultyLock.dll" (
    if exist "WickedDifficultyLock.dll.disabled" del /f /q "WickedDifficultyLock.dll.disabled" >nul 2>&1
    ren "WickedDifficultyLock.dll" "WickedDifficultyLock.dll.disabled"
    if not exist "WickedInsightMod.dll" if not exist "WickedInfiniteLives.dll" (
        if exist "version.dll" (
            if exist "version.dll.disabled" del /f /q "version.dll.disabled" >nul 2>&1
            ren "version.dll" "version.dll.disabled"
        )
    )
    echo [状态] 已关闭：最高难度锁定补丁
    echo [提示] 退出游戏重新启动后生效。
) else if exist "WickedDifficultyLock.dll.disabled" (
    ren "WickedDifficultyLock.dll.disabled" "WickedDifficultyLock.dll"
    if exist "version.dll.disabled" (
        if not exist "version.dll" ren "version.dll.disabled" "version.dll"
    )
    echo [状态] 已开启：最高难度锁定补丁（默认难度=2）
    echo [提示] 退出游戏重新启动后生效；联机时房主和队友需同时开启。
) else (
    echo [错误] 当前目录未找到 WickedDifficultyLock.dll！
    echo        请将本脚本放在游戏根目录（NoRestForTheWicked.exe 同级目录）。
)

echo.
pause

