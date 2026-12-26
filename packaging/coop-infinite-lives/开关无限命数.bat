@echo off
chcp 65001 >nul
cd /d "%~dp0"

echo ==================================================
echo   《恶意不息》瘟疫挑战无限命数(999) · 一键开关工具
echo ==================================================
echo.

if exist "WickedInfiniteLives.dll" (
    if exist "WickedInfiniteLives.dll.disabled" del /f /q "WickedInfiniteLives.dll.disabled" >nul 2>&1
    ren "WickedInfiniteLives.dll" "WickedInfiniteLives.dll.disabled"
    if not exist "WickedInsightMod.dll" if not exist "WickedDifficultyLock.dll" (
        if exist "version.dll" (
            if exist "version.dll.disabled" del /f /q "version.dll.disabled" >nul 2>&1
            ren "version.dll" "version.dll.disabled"
        )
    )
    echo [状态] 已关闭：瘟疫挑战无限命数补丁
    echo [提示] 退出游戏重新启动后生效。
) else if exist "WickedInfiniteLives.dll.disabled" (
    ren "WickedInfiniteLives.dll.disabled" "WickedInfiniteLives.dll"
    if exist "version.dll.disabled" (
        if not exist "version.dll" ren "version.dll.disabled" "version.dll"
    )
    echo [状态] 已开启：瘟疫挑战无限命数补丁（Lives 锁定 999 且永不减少）
    echo [提示] 退出游戏重新启动后生效；联机时房主和队友建议同时开启。
) else (
    echo [错误] 当前目录未找到 WickedInfiniteLives.dll！
    echo        请将本脚本放在游戏根目录（NoRestForTheWicked.exe 同级目录）。
)

echo.
pause
