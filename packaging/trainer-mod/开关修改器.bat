@echo off
chcp 65001 >nul
cd /d "%~dp0"

echo ==================================================
echo   《恶意不息》内置修改器 · 一键开关工具
echo ==================================================
echo.

if exist "WickedInsightMod.dll" (
    taskkill /f /im WickedTrainerOverlay.exe >nul 2>&1
    if exist "WickedInsightMod.dll.disabled" del /f /q "WickedInsightMod.dll.disabled" >nul 2>&1
    ren "WickedInsightMod.dll" "WickedInsightMod.dll.disabled"
    if not exist "WickedDifficultyLock.dll" if not exist "WickedInfiniteLives.dll" (
        if exist "version.dll" (
            if exist "version.dll.disabled" del /f /q "version.dll.disabled" >nul 2>&1
            ren "version.dll" "version.dll.disabled"
        )
        echo [状态] 已切换为：纯净原版（修改器已关闭）
    ) else (
        echo [状态] 已关闭内置修改器（其他联机补丁仍保持开启）
    )
    echo [提示] 退出游戏重新启动后生效。
) else if exist "WickedInsightMod.dll.disabled" (
    ren "WickedInsightMod.dll.disabled" "WickedInsightMod.dll"
    if exist "version.dll.disabled" (
        if not exist "version.dll" ren "version.dll.disabled" "version.dll"
    )
    echo [状态] 已切换为：修改器已开启
    echo [提示] 启动游戏后，按 F7 或 Home 打开修改器面板。
) else (
    echo [错误] 当前目录未找到 WickedInsightMod.dll 或 WickedInsightMod.dll.disabled！
    echo        请将本脚本与修改器文件一起放在游戏根目录（NoRestForTheWicked.exe 同级目录）。
)

echo.
pause

