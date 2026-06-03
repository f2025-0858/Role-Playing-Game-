package com.eldoria.items;

public final class ItemFactory {
    private ItemFactory() {}

    public static Item create(String itemName) {
        return switch (itemName) {
            case "Health Potion" -> new Potion("Health Potion", "Restores health during combat.", Potion.PotionType.HEALTH, 30);
            case "Mana Potion" -> new Potion("Mana Potion", "Restores mana during combat.", Potion.PotionType.MANA, 30);
            case "Iron Sword" -> new Weapon("Iron Sword", "A reliable sword from Ashvale.", 6);
            case "Magic Staff" -> new Weapon("Magic Staff", "A staff filled with old mine magic.", 10);
            case "Elven Bow" -> new Weapon("Elven Bow", "A silent bow from elder forests.", 8);
            case "Leather Armor" -> new Armor("Leather Armor", "Light armor for dangerous roads.", 5);
            case "Iron Shield" -> new Armor("Iron Shield", "A sturdy shield for direct combat.", 7);
            case "Magic Robe" -> new Armor("Magic Robe", "Cloth armor strengthened by spells.", 6);
            default -> new Potion(itemName, "A useful item.", Potion.PotionType.HEALTH, 20);
        };
    }
}
