package com.eldoria.characters;

public class Archer extends GameCharacter {
    public Archer(String name) {
        super(name, "A fast fighter who attacks from distance.", 95, 50, 15, 7, 18);
    }

    @Override
    public int performAttack() {
        return attack + 3;
    }

    @Override
    public String performDefend() {
        speed += 5;
        return getName() + " dodges swiftly. Speed increases by 5.";
    }

    @Override
    public String getClassName() {
        return "Archer";
    }
}
