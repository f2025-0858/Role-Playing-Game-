#ifndef QUEST_H
#define QUEST_H

#include <string>
#include "../core/Entity.h"
using namespace std;

enum class QuestStatus {
    NOT_STARTED,
    IN_PROGRESS,
    COMPLETED
};

class Quest : public Entity {
protected:
    QuestStatus status;
    int expReward;
    int goldReward;

public:
    Quest(const string& name, const string& description,
          int expReward, int goldReward);

    virtual ~Quest();

    QuestStatus getStatus()     const;
    int         getExpReward()  const;
    int         getGoldReward() const;

    void setStatus(QuestStatus s);
    bool isCompleted() const;

    void display() const override;

    virtual void checkProgress() = 0;
    virtual void complete()      = 0;
};

#endif