#pragma once

#include "cocos2d.h"
#include "model/ClassicGame.h"

class GameScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();

    //opens the saved game
    static cocos2d::Scene* createContinueScene();

    virtual bool init();

    // a selector callback
    void menuCloseCallback(cocos2d::Ref* pSender);

    // implement the "static create()" method manually
    CREATE_FUNC(GameScene);

private:
    void drawBoard(); //draws all cells again
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event* event); //moves the tiles

    ClassicGame game_;                   //the game shown on this screen
    cocos2d::Node* boardNode_ = nullptr; //holds everything drawBoard creates
    cocos2d::Label* scoreLabel_ = nullptr; 
    cocos2d::Label* statusLabel_ = nullptr;
};