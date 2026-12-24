#pragma once

#include "cocos2d.h"

// shows the best scores of finished classic games
class LeaderboardScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init();
    CREATE_FUNC(LeaderboardScene);
};