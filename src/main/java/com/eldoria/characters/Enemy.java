package com.eldoria.characters;

public class Enemy extends GameCharacter {
    private final int expReward;
    private final int goldReward;
    private int regenerationCounter;

    public Enemy(String name, String description,
                 int hp, int mp, int attack, int defense, int speed,
                 int expReward, int goldReward) {
        super(name, description, hp, mp, attack, defense, speed);
        this.expReward = expReward;
        this.goldReward = goldReward;
        this.regenerationCounter = 0;
    }

    public static Enemy create(String enemyName) {
        return switch (enemyName) {
            case "Goblin" -> new Enemy("Goblin", "A small forest thief.", 40, 0, 10, 3, 8, 30, 15);
            case "Wolf" -> new Enemy("Wolf", "A hungry wolf with sharp teeth.", 45, 0, 12, 2, 14, 35, 18);
            case "Skeleton" -> new Enemy("Skeleton", "A cursed guard from the mine.", 60, 0, 14, 5, 7, 50, 25);
            case "Troll" -> new Enemy("Troll", "A heavy monster with brutal strength.", 85, 0, 18, 7, 4, 70, 35);
            case "Swamp Monster" -> new Enemy("Swamp Monster", "A poisonous creature from the swamp.", 75, 0, 17, 6, 9, 75, 40);
            case "Dark Knight" -> new Enemy("Dark Knight", "Malachar's armored guard.", 95, 20, 20, 10, 10, 90, 55);
            case "Malachar" -> new Enemy("Malachar", "The dark lord of Eldoria.", 160, 100, 26, 12, 12, 150, 100);
            default -> new Enemy(enemyName, "A dangerous enemy.", 50, 0, 10, 4, 8, 30, 10);
        };
    }

    @Override
    public int performAttack() {
        if (getName().equals("Malachar") && mp >= 15) {
            mp -= 15;
            return attack + 14;
        }
        return attack;
    }

    public String afterTurnEffect() {
        if (!getName().equals("Malachar") || !isAlive()) {
            return "";
        }
        regenerationCounter++;
        if (regenerationCounter % 3 == 0) {
            heal(12);
            return "Malachar regenerates 12 HP.";
        }
        return "";
    }

    @Override
    public String performDefend() {
        defense += 1;
        return getName() + " hardens its stance.";
    }

    @Override
    public String getClassName() {
        return "Enemy";
    }

    public int getExpReward() {
        return expReward;
    }

    public int getGoldReward() {
        return goldReward;
    }
}
