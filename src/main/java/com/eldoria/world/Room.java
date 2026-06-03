package com.eldoria.world;

import com.eldoria.core.Entity;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Room extends Entity {
    private final List<String> items = new ArrayList<>();
    private final List<String> enemies = new ArrayList<>();
    private Room north;
    private Room south;
    private Room east;
    private Room west;
    private boolean visited;

    public Room(String name, String description) {
        super(name, description);
    }

    public void addItem(String item) { items.add(item); }
    public void addEnemy(String enemy) { enemies.add(enemy); }

    public void setNorth(Room north) { this.north = north; }
    public void setSouth(Room south) { this.south = south; }
    public void setEast(Room east) { this.east = east; }
    public void setWest(Room west) { this.west = west; }

    public Room getNorth() { return north; }
    public Room getSouth() { return south; }
    public Room getEast() { return east; }
    public Room getWest() { return west; }

    public boolean isVisited() { return visited; }
    public void setVisited(boolean visited) { this.visited = visited; }

    public List<String> getItems() { return Collections.unmodifiableList(items); }
    public List<String> getEnemies() { return Collections.unmodifiableList(enemies); }

    public void setItems(List<String> newItems) {
        items.clear();
        items.addAll(newItems);
    }

    public void setEnemies(List<String> newEnemies) {
        enemies.clear();
        enemies.addAll(newEnemies);
    }

    public boolean removeItem(String item) {
        return items.remove(item);
    }

    public boolean removeEnemy(String enemy) {
        return enemies.remove(enemy);
    }

    public List<String> availableDirections() {
        List<String> directions = new ArrayList<>();
        if (north != null) directions.add("North");
        if (south != null) directions.add("South");
        if (east != null) directions.add("East");
        if (west != null) directions.add("West");
        return directions;
    }

    @Override
    public String display() {
        StringBuilder builder = new StringBuilder();
        builder.append(getName()).append("\n\n");
        builder.append(getDescription()).append("\n\n");
        builder.append("Items here: ").append(items.isEmpty() ? "None" : String.join(", ", items)).append("\n");
        builder.append("Enemies here: ").append(enemies.isEmpty() ? "None" : String.join(", ", enemies)).append("\n");
        builder.append("Exits: ").append(String.join(", ", availableDirections())).append("\n");
        return builder.toString();
    }
}
