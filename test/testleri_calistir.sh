#!/bin/sh
# Bütün bilgisayar testlerini çalıştırır (Linux, macOS veya Windows'ta WSL / Git Bash + g++).
set -e
cd "$(dirname "$0")"
g++ -std=c++17 -Wall -I../otonom_robot test_kararlar.cpp ../otonom_robot/Kararlar.cpp \
    ../otonom_robot/PID.cpp ../otonom_robot/Komut.cpp -o /tmp/robot_test
/tmp/robot_test
./sketch_check.sh ../otonom_robot
