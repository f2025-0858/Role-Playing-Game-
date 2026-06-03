package com.eldoria.world;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Optional;
import java.util.Properties;

public class GameMap {
    private final List<Room> rooms = new ArrayList<>();
    private Room currentRoom;

    public GameMap() {
        buildMap();
    }

    private void buildMap() {
        Room village = new Room("Ashvale Village", "The last safe place in Eldoria. The village elder sends you into the darkening world.");
        Room forest = new Room("Dark Forest", "Goblins and wolves move between black trees. The road must be made safe again.");
        Room mine = new Room("Abandoned Mine", "A cold underground mine filled with skeletons, trolls, and hidden treasure.");
        Room swamp = new Room("Cursed Swamp", "A poisonous swamp. Each visit drains 5 HP from careless travelers.");
        Room castle = new Room("Malachar's Castle", "The final fortress at the edge of the world. Malachar waits inside.");

        village.addItem("Health Potion");
        village.addItem("Iron Sword");

        forest.addEnemy("Goblin");
        forest.addEnemy("Wolf");
        forest.addItem("Leather Armor");

        mine.addEnemy("Skeleton");
        mine.addEnemy("Troll");
        mine.addItem("Magic Staff");

        swamp.addEnemy("Swamp Monster");
        swamp.addItem("Mana Potion");

        castle.addEnemy("Dark Knight");
        castle.addEnemy("Malachar");

        village.setNorth(forest);
        forest.setSouth(village);
        forest.setNorth(mine);
        mine.setSouth(forest);
        mine.setEast(swamp);
        swamp.setWest(mine);
        swamp.setNorth(castle);
        castle.setSouth(swamp);

        rooms.addAll(List.of(village, forest, mine, swamp, castle));
        currentRoom = village;
        currentRoom.setVisited(true);
    }

    public Room getCurrentRoom() { return currentRoom; }
    public List<Room> getRooms() { return List.copyOf(rooms); }

    public boolean setCurrentRoomByName(String roomName) {
        Optional<Room> found = rooms.stream().filter(room -> room.getName().equals(roomName)).findFirst();
        found.ifPresent(room -> {
            currentRoom = room;
            currentRoom.setVisited(true);
        });
        return found.isPresent();
    }

    public boolean move(String direction) {
        Room next = switch (direction) {
            case "North" -> currentRoom.getNorth();
            case "South" -> currentRoom.getSouth();
            case "East" -> currentRoom.getEast();
            case "West" -> currentRoom.getWest();
            default -> null;
        };

        if (next == null) return false;
        currentRoom = next;
        currentRoom.setVisited(true);
        return true;
    }

    public void writeWorldState(Properties properties) {
        properties.setProperty("currentRoom", currentRoom.getName());
        for (int i = 0; i < rooms.size(); i++) {
            Room room = rooms.get(i);
            properties.setProperty("room." + i + ".name", room.getName());
            properties.setProperty("room." + i + ".items", String.join("|", room.getItems()));
            properties.setProperty("room." + i + ".enemies", String.join("|", room.getEnemies()));
        }
    }

    public void loadWorldState(Properties properties) {
        for (int i = 0; i < rooms.size(); i++) {
            Room room = rooms.get(i);
            room.setItems(split(properties.getProperty("room." + i + ".items", "")));
            room.setEnemies(split(properties.getProperty("room." + i + ".enemies", "")));
        }
        setCurrentRoomByName(properties.getProperty("currentRoom", "Ashvale Village"));
    }

    private List<String> split(String value) {
        if (value == null || value.isBlank()) return new ArrayList<>();
        return new ArrayList<>(Arrays.asList(value.split("\\|")));
    }
}
