#ifndef KILLQUEST_H
#define KILLQUEST_H

#include <string>
#include "Quest.h"
using namespace std;

class KillQuest : public Quest {
private:
    string enemyName;
    int    killsRequired;
    int    killsCurrent;

public:
    KillQuest(const string& name, const string& description,
              const string& enemyName, int killsRequired,
              int expReward, int goldReward);

    void addKill();
    void checkProgress() override;
    void complete()      override;
};

#endif