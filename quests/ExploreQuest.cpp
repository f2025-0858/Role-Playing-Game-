#include "ExploreQuest.h"
#include <iostream>
using namespace std;

ExploreQuest::ExploreQuest(const string& name, const string& description,
                           int roomsRequired,
                           int expReward, int goldReward)
    : Quest(name, description, expReward, goldReward),
      roomsRequired(roomsRequired), roomsVisited(0) {
    setStatus(QuestStatus::IN_PROGRESS);
}

void ExploreQuest::visitedRoom() {
    roomsVisited++;
    cout << "Rooms explored: " << roomsVisited << "/" << roomsRequired << "\n";
    checkProgress();
}

void ExploreQuest::checkProgress() {
    if (roomsVisited >= roomsRequired) {
        complete();
    }
}

void ExploreQuest::complete() {
    setStatus(QuestStatus::COMPLETED);
    cout << "\n*** Quest Complete: " << getName() << " ***\n";
    cout << "Reward: " << getExpReward() << " exp, " << getGoldReward() << " gold\n";
}