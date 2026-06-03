package com.eldoria.items;

import com.eldoria.characters.GameCharacter;

public class Armor extends Item {
    private final int defenseBonus;

    public Armor(String name, String description, int defenseBonus) {
        super(name, description);
        this.defenseBonus = defenseBonus;
    }

    @Override
    public String applyTo(GameCharacter player) {
        player.addDefense(defenseBonus);
        return player.getName() + " equipped " + getName() + ". Defense +" + defenseBonus + ".";
    }
}
