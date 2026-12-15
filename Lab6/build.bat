@echo off
cd /d "%~dp0"
where cl >nul 2>nul || (echo Open Developer Command Prompt for Visual Studio first.& pause & exit /b 1)
for %%f in (Lab6 Object2 Object3) do (
 cl /nologo /EHsc /std:c++17 /utf-8 /DUNICODE /D_UNICODE %%f.cpp /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib /OUT:%%f.exe
 if errorlevel 1 exit /b 1
)
echo Build complete. Run Lab6.exe.
pause
