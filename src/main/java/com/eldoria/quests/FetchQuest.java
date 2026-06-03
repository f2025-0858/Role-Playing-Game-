package com.eldoria.quests;

public class FetchQuest extends Quest {
    private final String targetItem;

    public FetchQuest(String name, String description, String targetItem) {
        super(name, description, 40, 60);
        this.targetItem = targetItem;
    }

    @Override
    public String update(String eventName) {
        if (isCompleted() || !eventName.equals(targetItem)) return "";
        complete();
        return "Quest complete: " + getName();
    }
}
