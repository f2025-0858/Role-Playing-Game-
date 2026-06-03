package com.eldoria.combat;

import com.eldoria.characters.Enemy;
import com.eldoria.characters.GameCharacter;

public class CombatSystem {
    public String playerAttack(GameCharacter player, Enemy enemy) {
        int damage = player.performAttack();
        enemy.takeDamage(damage);
        return player.getName() + " attacks " + enemy.getName() + " for " + damage + " damage.";
    }

    public String playerDefend(GameCharacter player) {
        return player.performDefend();
    }

    public String enemyTurn(GameCharacter player, Enemy enemy) {
        if (!enemy.isAlive()) {
            return "";
        }

        int damage = enemy.performAttack();
        player.takeDamage(damage);
        String result = enemy.getName() + " attacks " + player.getName() + " for " + damage + " damage.";
        String effect = enemy.afterTurnEffect();
        if (!effect.isBlank()) {
            result += "\n" + effect;
        }
        return result;
    }

    public String rewardPlayer(GameCharacter player, Enemy enemy) {
        player.addGold(enemy.getGoldReward());
        return player.gainExperience(enemy.getExpReward()) + "\n"
                + player.getName() + " received " + enemy.getGoldReward() + " gold.";
    }
}
