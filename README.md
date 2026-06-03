# Eldoria - The Dark Lord's Curse

JavaFX desktop RPG made from the original C++ OOP text RPG.

## What was improved

- Fantasy start menu styled like a dark RPG title screen.
- Background image for each area/level:
  - Ashvale Village
  - Dark Forest
  - Abandoned Mine
  - Cursed Swamp
  - Malachar's Castle
  - Victory screen
  - Game Over screen
- Music settings screen with buttons for:
  - Gravity / Infinity by TENDER
  - Bloodshot by TENDER
- Music volume slider.
- Narrator settings:
  - Enable/disable spoken narrator audio
  - Choose male or female voice
  - Narrator volume slider
- More visual combat using Attack/Defend/Potion/Run buttons.
- HP bars for the player and active enemy.
- Inventory screen.
- Save and Load buttons.
- Character cards for Warrior, Mage, and Archer.
- Victory and Game Over screens.
- Credits screen with all team members.

## Important music note

The actual TENDER songs are copyrighted, so the project does not include the MP3 files.

To make music work, place legally obtained MP3 files here:

```text
src/main/resources/com/eldoria/audio/
```

Use these exact filenames:

```text
gravity_infinity_tender.mp3
bloodshot_tender.mp3
```

If the music files are missing, the game still runs normally. The Settings screen will simply show a message in the game log.

## How to open in IntelliJ IDEA

1. Extract the zip file.
2. Open IntelliJ IDEA.
3. Click `File -> Open`.
4. Select the folder that contains `pom.xml`.
5. Let Maven load the project.
6. Run:

```text
src/main/java/com/eldoria/Main.java
```

Or run from terminal if Maven is installed:

```bash
mvn javafx:run
```

## Viva explanation, simple version

This project uses Object-Oriented Programming in Java. Every major game part is separated into classes:

- `GameCharacter` is the base class for characters.
- `Warrior`, `Mage`, and `Archer` inherit from `GameCharacter`.
- `Enemy` also inherits from `GameCharacter`.
- `Room` represents one location in the world.
- `GameMap` connects all rooms together.
- `CombatSystem` controls attack, defend, enemy turn, and rewards.
- `SaveManager` saves and loads the game using a properties file.
- `VoiceNarrator` controls narrator text and optional system voice.
- `MusicManager` controls background music and volume.
- `EldoriaApp` is the JavaFX GUI class. It controls the screens, buttons, HP bars, menus, inventory, settings, and credits.

The game is aligned with the story: the player starts in Ashvale Village, travels through the Dark Forest, Abandoned Mine, Cursed Swamp, and finally reaches Malachar's Castle. The final boss is Malachar. If the player defeats him, the Victory screen appears. If the player dies, the Game Over screen appears.

## OOP concepts used

### Encapsulation
Variables such as HP, MP, attack, defense, items, and enemies are kept inside classes and accessed through methods.

### Inheritance
`Warrior`, `Mage`, `Archer`, and `Enemy` inherit from `GameCharacter`.

### Polymorphism
Each character class has its own version of attack and defense behavior.

### Abstraction
`GameCharacter` is abstract because a general character should not be created directly. The player must choose a real class such as Warrior, Mage, or Archer.

## Latest Asset Update

This version includes the new images provided by the team and maps them to the correct game states:

- `intro_phase.jpg` is used for the introduction/story phase.
- `curse_of_eldoria.jpg` is used for the cursed Eldoria atmosphere and game-over mood.
- `character_select.jpg` is used for the Warrior, Mage, Archer selection screen.
- `world_map.jpg` is used in the new World Map screen.
- `quest_combat_items.jpg` is used for normal exploration gameplay.
- `inventory_items.jpg` is used for the Inventory screen.
- `malachar_castle_battle.jpg` is used for Malachar's Castle and the final battle.
- `ending_scene.jpg` is used for the ending/victory screen.

The MP3 file `armour_tender.mp3` has been added to `src/main/resources/com/eldoria/audio/`. The Settings screen now has a music volume slider, and the game plays the track in a loop as background music.

## Viva Explanation for New Media Features

The game uses JavaFX CSS background classes to show different images depending on the current screen or room. This keeps the Java code simple because the visual styling is handled in `style.css`. The music is controlled through a `MusicManager` class. It loads the MP3 from the resources folder, loops it using JavaFX `MediaPlayer`, and changes volume through a slider in the Settings screen.
