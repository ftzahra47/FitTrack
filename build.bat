@echo off
REM Builds FitTrack.exe with MinGW g++ (MSYS2). Run from the project root.
if not exist build mkdir build
windres resources\app.rc -O coff -o build\app_res.o
if errorlevel 1 goto :err
g++ -std=gnu++14 -O2 -Wall -mwindows -static -static-libgcc -static-libstdc++ -Isrc ^
  src\main.cpp src\core\DecisionTree.cpp src\core\Recommender.cpp src\storage\FileStorage.cpp ^
  build\app_res.o -o FitTrack.exe -lgdi32 -lcomctl32
if errorlevel 1 goto :err
echo Build OK: FitTrack.exe
exit /b 0
:err
echo Build FAILED
exit /b 1
