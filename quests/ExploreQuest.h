#ifndef EXPLOREQUEST_H
#define EXPLOREQUEST_H

#include <string>
#include "Quest.h"
using namespace std;

class ExploreQuest : public Quest {
private:
    int roomsRequired;
    int roomsVisited;

public:
    ExploreQuest(const string& name, const string& description,
                 int roomsRequired,
                 int expReward, int goldReward);

    void visitedRoom();
    void checkProgress() override;
    void complete()      override;
};

#endif