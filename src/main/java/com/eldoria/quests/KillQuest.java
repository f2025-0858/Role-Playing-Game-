package com.eldoria.quests;

public class KillQuest extends Quest {
    private final String targetEnemy;
    private final int requiredKills;
    private int currentKills;

    public KillQuest(String name, String description, String targetEnemy, int requiredKills) {
        super(name, description, 50, 70);
        this.targetEnemy = targetEnemy;
        this.requiredKills = requiredKills;
    }

    @Override
    public String update(String eventName) {
        if (isCompleted() || !eventName.equals(targetEnemy)) return "";
        currentKills++;
        if (currentKills >= requiredKills) {
            complete();
            return "Quest complete: " + getName();
        }
        return "Quest progress: " + currentKills + "/" + requiredKills + " " + targetEnemy + " defeated.";
    }
}
