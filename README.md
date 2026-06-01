# Eldoria: Text-Based RPG Engine
## OOP Final Project — 2nd Semester

### Team Members
- Muhammad Atif Ullah (Team Lead) — Core Engine, Entity, GameEngine
- Inshal Asmat — Characters, Combat System
- Usman Jan — World, Rooms, GameMap
- Rao Muhammad Ali Sohail — Items, Quests
- Hashir Ibrahim — Save System, Testing

### How to Run
g++ -std=c++17 main.cpp core/Entity.cpp core/GameEngine.cpp
characters/Character.cpp characters/Warrior.cpp characters/Mage.cpp
characters/Archer.cpp characters/Enemy.cpp combat/CombatSystem.cpp
world/Room.cpp world/GameMap.cpp items/Item.cpp items/Weapon.cpp
items/Armor.cpp items/Potion.cpp quests/Quest.cpp quests/KillQuest.cpp
quests/FetchQuest.cpp quests/ExploreQuest.cpp save/SaveManager.cpp
voice/VoiceNarrator.cpp -o Eldoria

### Features
- 5 playable locations
- 3 character classes (Warrior, Mage, Archer)
- Full combat system
- Items and Quests
- Save and Load system
- Voice Narrator
