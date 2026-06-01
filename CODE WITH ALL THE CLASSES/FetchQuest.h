#ifndef FETCHQUEST_H
#define FETCHQUEST_H

#include <string>
#include "Quest.h"
using namespace std;

class FetchQuest : public Quest {
private:
    string itemName;
    bool   itemFound;

public:
    FetchQuest(const string& name, const string& description,
               const string& itemName,
               int expReward, int goldReward);

    void foundItem();
    void checkProgress() override;
    void complete()      override;
};

#endif