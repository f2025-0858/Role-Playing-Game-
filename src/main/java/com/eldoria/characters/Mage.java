package com.eldoria.characters;

public class Mage extends GameCharacter {
    public Mage(String name) {
        super(name, "A powerful spell caster with high damage but low defense.", 80, 120, 25, 5, 10);
    }

    @Override
    public int performAttack() {
        if (mp >= 10) {
            mp -= 10;
            return attack + 12;
        }
        return attack;
    }

    @Override
    public String performDefend() {
        restoreMp(15);
        return getName() + " gathers magical energy and restores 15 MP.";
    }

    @Override
    public String getClassName() {
        return "Mage";
    }
}
