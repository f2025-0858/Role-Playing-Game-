package com.eldoria.characters;

import com.eldoria.core.Entity;

public abstract class GameCharacter extends Entity {
    protected int hp;
    protected int maxHp;
    protected int mp;
    protected int maxMp;
    protected int attack;
    protected int defense;
    protected int speed;
    protected int level;
    protected int experience;
    protected int gold;
    protected int healthPotions;
    protected int manaPotions;

    protected GameCharacter(String name, String description,
                            int hp, int mp, int attack, int defense, int speed) {
        super(name, description);
        this.hp = hp;
        this.maxHp = hp;
        this.mp = mp;
        this.maxMp = mp;
        this.attack = attack;
        this.defense = defense;
        this.speed = speed;
        this.level = 1;
        this.experience = 0;
        this.gold = 0;
        this.healthPotions = 0;
        this.manaPotions = 0;
    }

    public int getHp() { return hp; }
    public int getMaxHp() { return maxHp; }
    public int getMp() { return mp; }
    public int getMaxMp() { return maxMp; }
    public int getAttack() { return attack; }
    public int getDefense() { return defense; }
    public int getSpeed() { return speed; }
    public int getLevel() { return level; }
    public int getExperience() { return experience; }
    public int getGold() { return gold; }
    public int getHealthPotions() { return healthPotions; }
    public int getManaPotions() { return manaPotions; }

    public void setHp(int hp) {
        this.hp = Math.max(0, Math.min(hp, maxHp));
    }

    public void setMp(int mp) {
        this.mp = Math.max(0, Math.min(mp, maxMp));
    }

    public void setFullStats(int hp, int maxHp, int mp, int maxMp,
                             int attack, int defense, int speed,
                             int level, int experience, int gold,
                             int healthPotions, int manaPotions) {
        this.maxHp = maxHp;
        this.maxMp = maxMp;
        this.attack = attack;
        this.defense = defense;
        this.speed = speed;
        this.level = level;
        this.experience = experience;
        this.gold = gold;
        this.healthPotions = healthPotions;
        this.manaPotions = manaPotions;
        setHp(hp);
        setMp(mp);
    }

    public void addAttack(int amount) { attack += amount; }
    public void addDefense(int amount) { defense += amount; }
    public void addGold(int amount) { gold += amount; }
    public void addHealthPotion(int amount) { healthPotions += amount; }
    public void addManaPotion(int amount) { manaPotions += amount; }

    public boolean useHealthPotion() {
        if (healthPotions <= 0) return false;
        healthPotions--;
        heal(30);
        return true;
    }

    public boolean useManaPotion() {
        if (manaPotions <= 0) return false;
        manaPotions--;
        restoreMp(30);
        return true;
    }

    public boolean isAlive() {
        return hp > 0;
    }

    public void takeDamage(int damage) {
        int realDamage = Math.max(1, damage - defense / 2);
        setHp(hp - realDamage);
    }

    public void heal(int amount) {
        setHp(hp + amount);
    }

    public void restoreMp(int amount) {
        setMp(mp + amount);
    }

    public String gainExperience(int amount) {
        experience += amount;
        StringBuilder result = new StringBuilder(getName() + " gained " + amount + " experience.");
        while (experience >= level * 100) {
            experience -= level * 100;
            result.append("\n").append(levelUp());
        }
        return result.toString();
    }

    private String levelUp() {
        level++;
        maxHp += 10;
        maxMp += 5;
        attack += 3;
        defense += 2;
        speed += 1;
        hp = maxHp;
        mp = maxMp;
        return getName() + " leveled up to Level " + level + "!";
    }

    @Override
    public String display() {
        return getName() + " (" + getClassName() + ")\n"
                + "HP: " + hp + "/" + maxHp + "   MP: " + mp + "/" + maxMp + "\n"
                + "ATK: " + attack + "   DEF: " + defense + "   SPD: " + speed + "\n"
                + "Level: " + level + "   EXP: " + experience + "   Gold: " + gold + "\n"
                + "Health Potions: " + healthPotions + "   Mana Potions: " + manaPotions;
    }

    public abstract int performAttack();
    public abstract String performDefend();
    public abstract String getClassName();
}
