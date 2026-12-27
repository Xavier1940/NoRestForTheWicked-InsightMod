@echo off
chcp 65001 >nul
cd /d "%~dp0"

echo ==================================================
echo   《恶意不息》联机最高难度锁定补丁 · 一键开关
echo ==================================================
echo.

if exist "WickedDifficultyLock.dll" (
    if exist "WickedDifficultyLock.dll.disabled" del /f /q "WickedDifficultyLock.dll.disabled" >nul 2>&1
    ren "WickedDifficultyLock.dll" "WickedDifficultyLock.dll.disabled"
    if not exist "WickedInsightMod.dll" if not exist "WickedInfiniteLives.dll" (
        if exist "hid.dll" (
            if exist "hid.dll.disabled" del /f /q "hid.dll.disabled" >nul 2>&1
            ren "hid.dll" "hid.dll.disabled"
        )
    )
    echo [状态] 已关闭最高难度锁定补丁（不影响汉化补丁等其他 Mod）
) else if exist "WickedDifficultyLock.dll.disabled" (
    ren "WickedDifficultyLock.dll.disabled" "WickedDifficultyLock.dll"
    if exist "hid.dll.disabled" (
        if not exist "hid.dll" ren "hid.dll.disabled" "hid.dll"
    )
    echo [状态] 已开启最高难度锁定补丁
) else (
    echo [错误] 未找到 WickedDifficultyLock.dll！请放在游戏根目录运行。
)

echo.
pause
