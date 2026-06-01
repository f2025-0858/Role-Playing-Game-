#include "Quest.h"
#include <iostream>
using namespace std;

Quest::Quest(const string& name, const string& description,
             int expReward, int goldReward)
    : Entity(name, description),
      status(QuestStatus::NOT_STARTED),
      expReward(expReward), goldReward(goldReward) {}

Quest::~Quest() {}

QuestStatus Quest::getStatus()     const { return status; }
int         Quest::getExpReward()  const { return expReward; }
int         Quest::getGoldReward() const { return goldReward; }

void Quest::setStatus(QuestStatus s) { status = s; }

bool Quest::isCompleted() const { return status == QuestStatus::COMPLETED; }

void Quest::display() const {
    cout << "\n--- Quest: " << getName() << " ---\n";
    cout << getDescription() << "\n";
    cout << "Reward: " << expReward << " exp, " << goldReward << " gold\n";
    if (status == QuestStatus::NOT_STARTED)  cout << "Status: Not Started\n";
    else if (status == QuestStatus::IN_PROGRESS) cout << "Status: In Progress\n";
    else cout << "Status: Completed\n";
}