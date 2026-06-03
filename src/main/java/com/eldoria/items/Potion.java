package com.eldoria.items;

import com.eldoria.characters.GameCharacter;

public class Potion extends Item {
    public enum PotionType { HEALTH, MANA }

    private final PotionType type;
    private final int amount;

    public Potion(String name, String description, PotionType type, int amount) {
        super(name, description);
        this.type = type;
        this.amount = amount;
    }

    @Override
    public String applyTo(GameCharacter player) {
        if (type == PotionType.HEALTH) {
            player.addHealthPotion(1);
            return player.getName() + " stored a Health Potion. It restores " + amount + " HP in combat.";
        }
        player.addManaPotion(1);
        return player.getName() + " stored a Mana Potion. It restores " + amount + " MP in combat.";
    }
}
