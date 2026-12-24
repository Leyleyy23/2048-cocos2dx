#pragma once

#include "cocos2d.h"

// the first screen: start a game or quit
class MenuScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init();
    CREATE_FUNC(MenuScene);
};