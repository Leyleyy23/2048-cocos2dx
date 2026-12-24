#pragma once

#include "cocos2d.h"
#include "model/ClassicGame.h"
#include <memory>
#include "model/ChallengeGame.h"

class GameScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();

    //opens the saved game
    static cocos2d::Scene* createContinueScene();

    // opens a challenge level
    static cocos2d::Scene* createChallengeScene(const Level& level);

    virtual bool init();

    // a selector callback
    void menuCloseCallback(cocos2d::Ref* pSender);

    // implement the "static create()" method manually
    CREATE_FUNC(GameScene);

private:
    //draws all cells again 
    void drawBoard(); 
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event); //moves the tiles

    //game is shown on this screen 
    std::unique_ptr<Game> game_;
    //same game but only set in classic mode 
    ClassicGame* classic_ = nullptr;

     //only set in challenge mode
    ChallengeGame* challenge_ = nullptr;

    //holds everything drawBoard creates
    cocos2d::Node* boardNode_ = nullptr;
    cocos2d::Label* scoreLabel_ = nullptr; 
    cocos2d::Label* statusLabel_ = nullptr;
};