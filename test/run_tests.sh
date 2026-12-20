#!/bin/sh
# Runs all host tests (Linux, macOS, or Windows with WSL / Git Bash + g++).
set -e
cd "$(dirname "$0")"
g++ -std=c++17 -Wall -I../autonomous_robot test_decisions.cpp ../autonomous_robot/Decisions.cpp \
    ../autonomous_robot/PID.cpp ../autonomous_robot/Command.cpp -o /tmp/robot_test
/tmp/robot_test
./sketch_check.sh ../autonomous_robot
