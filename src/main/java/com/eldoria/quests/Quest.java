package com.eldoria.quests;

import com.eldoria.core.Entity;

public abstract class Quest extends Entity {
    private boolean completed;
    private final int goldReward;
    private final int experienceReward;

    protected Quest(String name, String description, int goldReward, int experienceReward) {
        super(name, description);
        this.goldReward = goldReward;
        this.experienceReward = experienceReward;
    }

    public boolean isCompleted() {
        return completed;
    }

    protected void complete() {
        completed = true;
    }

    public int getGoldReward() {
        return goldReward;
    }

    public int getExperienceReward() {
        return experienceReward;
    }

    public abstract String update(String eventName);

    @Override
    public String display() {
        return getName() + ": " + getDescription() + " [" + (completed ? "Complete" : "Active") + "]";
    }
}
