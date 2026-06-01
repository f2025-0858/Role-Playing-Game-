# Eldoria Text-Based RPG Engine

This is a second semester C++ Object-Oriented Programming project.
The game is a console-based RPG set in Eldoria, where the player chooses a class, explores rooms, fights enemies, collects items, saves progress, and tries to defeat Malachar.

## Main OOP Concepts Used

- Encapsulation: character stats are protected/private and changed through class methods.
- Inheritance: Warrior, Mage, Archer, and Enemy inherit from Character. Items and quests also use base classes.
- Polymorphism: each character class has its own performAttack(), performDefend(), and getClassName().
- Abstraction: Entity, Character, Item, and Quest are base classes that organize common behavior.

## Main Additions in This Version

- Fixed folder/include-case problems so the project compiles more reliably.
- Added a VoiceNarrator class.
- Added a deep male narrator text effect before every area and before the available choices.
- Added optional Windows text-to-speech narrator audio from the main menu.
- Added a dynamic menu that only shows choices that are actually available in the current room.
- Added save/load for player class, stats, current room, remaining room items, and remaining room enemies.
- Added item pickup effects for Health Potion, Mana Potion, Iron Sword, Leather Armor, and Magic Staff.
- Added basic input validation so wrong menu input does not break the program.
- Implemented Armor.cpp, which was missing in the original project.

## Compile Command

Use this from inside the project folder:

```bash
g++ -std=c++17 main.cpp core/*.cpp characters/*.cpp combat/*.cpp world/*.cpp items/*.cpp quests/*.cpp save/*.cpp voice/*.cpp -I. -o RPGEngine
```

Run on Linux/macOS:

```bash
./RPGEngine
```

Run on Windows PowerShell:

```powershell
.\RPGEngine.exe
```

## Narrator Voice

The game always prints narrator lines like this:

```text
[Deep Male Narrator]: In Dark Forest, your available choices are...
```

The optional real audio narrator can be turned on from the main menu. It uses Windows text-to-speech through PowerShell, so it is mainly for Windows. If it is not available, the game still works because the text narrator remains.

## Save System Explanation for Viva

The SaveManager class writes the important game data into `savegame.txt`. It saves the player's name, class, stats, current room, remaining room items, and remaining room enemies. When the player continues the last game, GameEngine reads the file, recreates the correct player class, restores the stats, rebuilds the map, and places the player back in the saved room.
