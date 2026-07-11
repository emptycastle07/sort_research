@echo off
g++ -O3 -DNDEBUG -march=native -static Main.cpp -o main_release.exe -Wl,--stack=134217728
main_release.exe > output.csv