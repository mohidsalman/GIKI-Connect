@echo off
REM Builds Linkup and the benchmark with MinGW g++ (MSYS2).
REM -static bundles the C++ runtime into the .exe, so it runs on any Windows PC
REM and cannot pick up a mismatched libstdc++ DLL from another program on PATH.

echo Building linkup.exe ...
g++ -std=c++17 -O2 -Wall -static -o linkup.exe main.cpp src\App.cpp src\BST.cpp src\Graph.cpp src\HashMap.cpp src\PostList.cpp src\SocialNetwork.cpp src\Storage.cpp src\Utils.cpp
if errorlevel 1 goto fail

echo Building benchmark.exe ...
g++ -std=c++17 -O2 -Wall -static -o benchmark.exe benchmark.cpp src\Graph.cpp src\HashMap.cpp src\BST.cpp
if errorlevel 1 goto fail

echo.
echo Done. Run:  linkup.exe     or     benchmark.exe
goto end

:fail
echo.
echo BUILD FAILED. Is g++ installed and on PATH?  (g++ --version)

:end
