#!/bin/sh
g++ -std=c++17 main.cpp core/*.cpp characters/*.cpp combat/*.cpp world/*.cpp items/*.cpp quests/*.cpp save/*.cpp voice/*.cpp -I. -o RPGEngine
