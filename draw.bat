@echo off
setlocal
cd /d "%~dp0"
if not exist bin\differentiator.exe call build.bat
if not exist bin\differentiator.exe exit /b 1
if not exist output mkdir output

bin\differentiator.exe --dot %*
if errorlevel 1 exit /b 1

for %%T in (expression derivative simplified) do (
    dot -Tpng "output\%%T.dot" -o "output\%%T.png"
    if errorlevel 1 exit /b 1
)
echo Graphs saved to "%CD%\output"
