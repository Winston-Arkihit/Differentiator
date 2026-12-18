@echo off
setlocal
cd /d "%~dp0"
if not exist bin mkdir bin

set "FLAGS=-std=c11 -Wall -Wextra -Wpedantic -g3 -O0 -Iinclude"
set "TREE_SOURCES=src\tree.c src\parser.c src\diff.c src\simplify.c"

gcc %FLAGS% src\main.c src\console.c src\graphviz.c %TREE_SOURCES% -o bin\differentiator.exe -lm
if errorlevel 1 exit /b 1
echo Built bin\differentiator.exe
exit /b 0
