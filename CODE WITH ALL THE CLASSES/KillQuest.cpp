#include "KillQuest.h"
#include <iostream>
using namespace std;

KillQuest::KillQuest(const string& name, const string& description,
                     const string& enemyName, int killsRequired,
                     int expReward, int goldReward)
    : Quest(name, description, expReward, goldReward),
      enemyName(enemyName),
      killsRequired(killsRequired),
      killsCurrent(0) {
    setStatus(QuestStatus::IN_PROGRESS);
}

void KillQuest::addKill() {
    killsCurrent++;
    cout << "Kill progress: " << killsCurrent << "/" << killsRequired << "\n";
    checkProgress();
}

void KillQuest::checkProgress() {
    if (killsCurrent >= killsRequired) {
        complete();
    }
}

void KillQuest::complete() {
    setStatus(QuestStatus::COMPLETED);
    cout << "\n*** Quest Complete: " << getName() << " ***\n";
    cout << "Reward: " << getExpReward() << " exp, " << getGoldReward() << " gold\n";
}