package com.eldoria.items;

import com.eldoria.characters.GameCharacter;

public class Weapon extends Item {
    private final int attackBonus;

    public Weapon(String name, String description, int attackBonus) {
        super(name, description);
        this.attackBonus = attackBonus;
    }

    @Override
    public String applyTo(GameCharacter player) {
        player.addAttack(attackBonus);
        return player.getName() + " equipped " + getName() + ". Attack +" + attackBonus + ".";
    }
}
