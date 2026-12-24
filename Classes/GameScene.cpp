/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "GameScene.h"
#include "MenuScene.h"
#include "SaveManager.h"
#include "Leaderboard.h"

USING_NS_CC;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

Scene* GameScene::createContinueScene()
{
    auto scene = GameScene::create();
    if (scene != nullptr)
    {
        //if this fails, it stays a new game
        SaveManager::loadGame(*scene->classic_);
        scene->drawBoard();
    }
    return scene;
}


Scene* GameScene::createChallengeScene(const Level& level)
{
    auto scene = GameScene::create();
    
    if (scene != nullptr)
    {
        //not a classi cgame
        scene->classic_ = nullptr;

        scene->challenge_ = new ChallengeGame(level);

        //show challange instead of classic game
        scene->game_.reset(scene->challenge_);
        scene->drawBoard();
    }
    return scene;
}

// Print useful error message instead of segfaulting when files are not there.
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in GameScene.cpp\n");
}

// on "init" you need to initialize your instance
bool GameScene::init()
{
    //////////////////////////////
    // 1. super init first
    if ( !Scene::init() )
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    /////////////////////////////
    // 2. add a menu item with "X" image, which is clicked to quit the program
    //    you may modify it.

    // add a "close" icon to exit the progress. it's an autorelease object
    auto closeItem = MenuItemImage::create(
                                           "CloseNormal.png",
                                           "CloseSelected.png",
                                           CC_CALLBACK_1(GameScene::menuCloseCallback, this));

    if (closeItem == nullptr ||
        closeItem->getContentSize().width <= 0 ||
        closeItem->getContentSize().height <= 0)
    {
        problemLoading("'CloseNormal.png' and 'CloseSelected.png'");
    }
    else
    {
        float x = origin.x + visibleSize.width - closeItem->getContentSize().width/2;
        float y = origin.y + closeItem->getContentSize().height/2;
        closeItem->setPosition(Vec2(x,y));
    }

    // create menu, it's an autorelease object
    auto menu = Menu::create(closeItem, NULL);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 1);

    /////////////////////////////
    // 3. add your codes below...

       // light background behind everything
    auto background = LayerColor::create(Color4B(250, 248, 239, 255));
    this->addChild(background, -1);

    // score above the board
    scoreLabel_ = Label::createWithTTF("", "fonts/arial.ttf", 32);
    scoreLabel_->setTextColor(Color4B(119, 110, 101, 255));
    scoreLabel_->setPosition(Vec2(240, 600));
    this->addChild(scoreLabel_);

    // status text: 2048 reached or game over
    statusLabel_ = Label::createWithTTF("", "fonts/arial.ttf", 24);
    statusLabel_->setTextColor(Color4B(200, 80, 50, 255));
    statusLabel_->setPosition(Vec2(240, 558));
    this->addChild(statusLabel_);

    //starting with a classic game 
    classic_ = new ClassicGame(); 
    game_.reset(classic_);

    // the board
    boardNode_ = Node::create();
    boardNode_->setPosition(Vec2(15, 80));
    this->addChild(boardNode_);
    drawBoard();

    // call onKeyPressed on every key press
    auto listener = EventListenerKeyboard::create();
    listener->onKeyPressed = CC_CALLBACK_2(GameScene::onKeyPressed, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}

void GameScene::menuCloseCallback(Ref* pSender)
{
    //Close the cocos2d-x game scene and quit the application
    Director::getInstance()->end();

    /*To navigate back to native iOS screen(if present) without quitting the application  ,do not use Director::getInstance()->end() as given above,instead trigger a custom event created in RootViewController.mm as below*/

    //EventCustom customEndEvent("game_->scene_close_event");
    //_eventDispatcher->dispatchEvent(&customEndEvent);


}

void GameScene::drawBoard()
{
    boardNode_->removeAllChildren(); //clear the old drawing

    const Board& board = game_->board();
    const float boardWidth = 450;
    const float gap = 10;
    const float cellSize = (boardWidth - gap * (board.size() + 1)) / board.size();

    for (int row = 0; row < board.size(); ++row)
    {
        for (int col = 0; col < board.size(); ++col)
        {
            float x = gap + col * (cellSize + gap);
            float y = gap + (board.size() - 1 - row) * (cellSize + gap); //row 0 is at the top

            auto cell = LayerColor::create(Color4B(205, 193, 180, 255), cellSize, cellSize);
            cell->setPosition(Vec2(x, y));
            boardNode_->addChild(cell);

            int value = board.at(row, col);
            if (value != 0)
            {   
                auto label = Label::createWithTTF(std::to_string(value), "fonts/Marker Felt.ttf", 40);
                
                label->setTextColor(Color4B(119, 110, 101, 255));
                label->setPosition(Vec2(x + cellSize / 2, y + cellSize / 2)); 

                boardNode_->addChild(label);
            }
        }
    }


    if (challenge_ != nullptr)
    {
        // challenge mode target and moves left
        scoreLabel_->setString("Target: " + std::to_string(challenge_->level().target) +
                               "   Moves left: " + std::to_string(challenge_->movesLeft()));

    if (challenge_->hasWon())
    {
        statusLabel_->setString("Solved! R: again, M: menu");
    }
        else if (challenge_->isGameOver())
        {
            statusLabel_->setString("Not solved. R: retry, M: menu");
        }
        else
        {
            statusLabel_->setString("");
        }
    }
    else
    {
            //classic mode: score and game status
        scoreLabel_->setString("Score: " + std::to_string(game_->score()));

        if(game_->isGameOver())
        {
            statusLabel_->setString("Game over! R: restart, M: menu");
        }
        else if ( game_->hasWon())
        {
            statusLabel_->setString("You reached 2048! Keep going");
        }

        else
        {
            statusLabel_->setString("");
        }
    }
}

void GameScene::onKeyPressed(EventKeyboard::KeyCode keyCode, Event* event)
{
    bool changed = false; //true if this key changed the game

    switch (keyCode)
    {
        case EventKeyboard::KeyCode::KEY_LEFT_ARROW:
            changed = game_->move(Direction::Left);
            break;
        case EventKeyboard::KeyCode::KEY_RIGHT_ARROW:
            changed = game_->move(Direction::Right);
            break;
        case EventKeyboard::KeyCode::KEY_UP_ARROW:
            changed = game_->move(Direction::Up);
            break;
        case EventKeyboard::KeyCode::KEY_DOWN_ARROW:
            changed = game_->move(Direction::Down);
            break;
        case EventKeyboard::KeyCode::KEY_R:
            game_->startNewGame();
            changed = true;
            break;
        case EventKeyboard::KeyCode::KEY_M:
            Director::getInstance()->replaceScene(MenuScene::createScene());
            return;
        default:
            return; //other keys do nothing
    }

    if (!changed)
    {
        return; //nothing to draw or save
    }

    drawBoard();

    if (classic_ == nullptr)
    {
        //challenges are not saved and not on the leaderboard
        return; 
    }

    if (game_->isGameOver())
    {
        Leaderboard::addScore(game_->score()); //only finished games count
        SaveManager::deleteSave();            //nothing left to continue
    }
    else
    {
        SaveManager::saveGame(*classic_);
    }
}