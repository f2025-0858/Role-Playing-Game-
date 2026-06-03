package com.eldoria.items;

import com.eldoria.characters.GameCharacter;
import com.eldoria.core.Entity;

public abstract class Item extends Entity {
    protected Item(String name, String description) {
        super(name, description);
    }

    public abstract String applyTo(GameCharacter player);

    @Override
    public String display() {
        return getName() + " - " + getDescription();
    }
}
