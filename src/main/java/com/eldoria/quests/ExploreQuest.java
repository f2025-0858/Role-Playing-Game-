package com.eldoria.quests;

import java.util.HashSet;
import java.util.Set;

public class ExploreQuest extends Quest {
    private final Set<String> requiredRooms;
    private final Set<String> visitedRooms = new HashSet<>();

    public ExploreQuest(String name, String description, Set<String> requiredRooms) {
        super(name, description, 60, 80);
        this.requiredRooms = new HashSet<>(requiredRooms);
    }

    @Override
    public String update(String eventName) {
        if (isCompleted() || !requiredRooms.contains(eventName)) return "";
        visitedRooms.add(eventName);
        if (visitedRooms.containsAll(requiredRooms)) {
            complete();
            return "Quest complete: " + getName();
        }
        return "Quest progress: explored " + visitedRooms.size() + "/" + requiredRooms.size() + " required areas.";
    }
}
