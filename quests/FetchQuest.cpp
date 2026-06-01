#include "FetchQuest.h"
#include <iostream>
using namespace std;

FetchQuest::FetchQuest(const string& name, const string& description,
                       const string& itemName,
                       int expReward, int goldReward)
    : Quest(name, description, expReward, goldReward),
      itemName(itemName), itemFound(false) {
    setStatus(QuestStatus::IN_PROGRESS);
}

void FetchQuest::foundItem() {
    itemFound = true;
    cout << "You found the " << itemName << "!\n";
    checkProgress();
}

void FetchQuest::checkProgress() {
    if (itemFound) {
        complete();
    }
}

void FetchQuest::complete() {
    setStatus(QuestStatus::COMPLETED);
    cout << "\n*** Quest Complete: " << getName() << " ***\n";
    cout << "Reward: " << getExpReward() << " exp, " << getGoldReward() << " gold\n";
}