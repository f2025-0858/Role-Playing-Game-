package com.eldoria.characters;

public class Warrior extends GameCharacter {
    public Warrior(String name) {
        super(name, "A strong fighter with high attack and defense.", 120, 30, 18, 12, 8);
    }

    @Override
    public int performAttack() {
        return attack + 5;
    }

    @Override
    public String performDefend() {
        defense += 2;
        return getName() + " raises a shield. Defense increases by 2.";
    }

    @Override
    public String getClassName() {
        return "Warrior";
    }
}
