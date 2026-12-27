@echo off
chcp 65001 >nul
cd /d "%~dp0"

echo ==================================================
echo   《恶意不息》联机瘟疫无限命数补丁 · 一键开关
echo ==================================================
echo.

if exist "WickedInfiniteLives.dll" (
    if exist "WickedInfiniteLives.dll.disabled" del /f /q "WickedInfiniteLives.dll.disabled" >nul 2>&1
    ren "WickedInfiniteLives.dll" "WickedInfiniteLives.dll.disabled"
    if not exist "WickedInsightMod.dll" if not exist "WickedDifficultyLock.dll" (
        if exist "hid.dll" (
            if exist "hid.dll.disabled" del /f /q "hid.dll.disabled" >nul 2>&1
            ren "hid.dll" "hid.dll.disabled"
        )
    )
    echo [状态] 已关闭瘟疫无限命数补丁（不影响汉化补丁等其他 Mod）
) else if exist "WickedInfiniteLives.dll.disabled" (
    ren "WickedInfiniteLives.dll.disabled" "WickedInfiniteLives.dll"
    if exist "hid.dll.disabled" (
        if not exist "hid.dll" ren "hid.dll.disabled" "hid.dll"
    )
    echo [状态] 已开启瘟疫无限命数补丁
) else (
    echo [错误] 未找到 WickedInfiniteLives.dll！请放在游戏根目录运行。
)

echo.
pause
