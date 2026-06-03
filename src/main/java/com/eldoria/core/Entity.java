package com.eldoria.core;

public abstract class Entity {
    private static int nextId = 1;

    private final int id;
    private String name;
    private String description;

    protected Entity(String name, String description) {
        this.id = nextId++;
        this.name = name;
        this.description = description;
    }

    public int getId() {
        return id;
    }

    public String getName() {
        return name;
    }

    public void setName(String name) {
        this.name = name;
    }

    public String getDescription() {
        return description;
    }

    public void setDescription(String description) {
        this.description = description;
    }

    public abstract String display();
}
