@echo off
echo ========================================
echo   Building Application.....
echo ========================================
echo.

REM 
g++ -o ./exe/Logic++.exe ^
    src/main.cpp ^
    src/tokenizer.cpp ^
    src/mintermsgenerator.cpp ^
    src/minimizer.cpp ^
    src/utils.cpp ^
    src/display.cpp ^
    src/animation.cpp ^
    "C:\\rlImGui\\rlImGui.cpp" ^
    "C:\\imgui\\imgui.cpp" ^
    "C:\\imgui\\imgui_draw.cpp" ^
    "C:\\imgui\\imgui_tables.cpp" ^
    "C:\\imgui\\imgui_widgets.cpp" ^
    -IC:/msys64/ucrt64/include ^
    -LC:/msys64/ucrt64/lib ^
    -lraylib -lopengl32 -lgdi32 -lwinmm ^
    -O2 -Wno-sign-compare -Wno-unused-variable

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo   Build Successful!
    echo   Run: Logic++.exe
    echo ========================================
) else (
    echo.
    echo ========================================
    echo   Build Failed!
    echo ========================================
)

pause
