package com.eldoria.save;

import com.eldoria.characters.Archer;
import com.eldoria.characters.GameCharacter;
import com.eldoria.characters.Mage;
import com.eldoria.characters.Warrior;
import com.eldoria.world.GameMap;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Properties;

public class SaveManager {
    private final Path saveFile = Path.of("eldoria_save.properties");

    public boolean saveExists() {
        return Files.exists(saveFile);
    }

    public boolean saveGame(GameCharacter player, GameMap map) {
        Properties properties = new Properties();
        properties.setProperty("playerName", player.getName());
        properties.setProperty("playerClass", player.getClassName());
        properties.setProperty("hp", String.valueOf(player.getHp()));
        properties.setProperty("maxHp", String.valueOf(player.getMaxHp()));
        properties.setProperty("mp", String.valueOf(player.getMp()));
        properties.setProperty("maxMp", String.valueOf(player.getMaxMp()));
        properties.setProperty("attack", String.valueOf(player.getAttack()));
        properties.setProperty("defense", String.valueOf(player.getDefense()));
        properties.setProperty("speed", String.valueOf(player.getSpeed()));
        properties.setProperty("level", String.valueOf(player.getLevel()));
        properties.setProperty("experience", String.valueOf(player.getExperience()));
        properties.setProperty("gold", String.valueOf(player.getGold()));
        properties.setProperty("healthPotions", String.valueOf(player.getHealthPotions()));
        properties.setProperty("manaPotions", String.valueOf(player.getManaPotions()));
        map.writeWorldState(properties);

        try (OutputStream outputStream = Files.newOutputStream(saveFile)) {
            properties.store(outputStream, "Eldoria RPG JavaFX save file");
            return true;
        } catch (IOException exception) {
            return false;
        }
    }

    public LoadedGame loadGame() {
        Properties properties = new Properties();
        try (InputStream inputStream = Files.newInputStream(saveFile)) {
            properties.load(inputStream);
        } catch (IOException exception) {
            return null;
        }

        String playerName = properties.getProperty("playerName", "Hero");
        String playerClass = properties.getProperty("playerClass", "Warrior");
        GameCharacter player = createPlayer(playerClass, playerName);
        player.setFullStats(
                getInt(properties, "hp", player.getHp()),
                getInt(properties, "maxHp", player.getMaxHp()),
                getInt(properties, "mp", player.getMp()),
                getInt(properties, "maxMp", player.getMaxMp()),
                getInt(properties, "attack", player.getAttack()),
                getInt(properties, "defense", player.getDefense()),
                getInt(properties, "speed", player.getSpeed()),
                getInt(properties, "level", player.getLevel()),
                getInt(properties, "experience", player.getExperience()),
                getInt(properties, "gold", player.getGold()),
                getInt(properties, "healthPotions", player.getHealthPotions()),
                getInt(properties, "manaPotions", player.getManaPotions())
        );

        GameMap map = new GameMap();
        map.loadWorldState(properties);
        return new LoadedGame(player, map);
    }

    public void deleteSave() {
        try {
            Files.deleteIfExists(saveFile);
        } catch (IOException ignored) {
            // Delete failure is not fatal for gameplay.
        }
    }

    public GameCharacter createPlayer(String playerClass, String name) {
        return switch (playerClass) {
            case "Mage" -> new Mage(name);
            case "Archer" -> new Archer(name);
            default -> new Warrior(name);
        };
    }

    private int getInt(Properties properties, String key, int defaultValue) {
        try {
            return Integer.parseInt(properties.getProperty(key, String.valueOf(defaultValue)));
        } catch (NumberFormatException exception) {
            return defaultValue;
        }
    }

    public record LoadedGame(GameCharacter player, GameMap map) {}
}
