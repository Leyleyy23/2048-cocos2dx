#include "MenuScene.h"
#include "GameScene.h"
#include "SaveManager.h"
#include "LeaderboardScene.h"

USING_NS_CC;

Scene* MenuScene::createScene()
{
    return MenuScene::create();
}

bool MenuScene::init()
{
    
    if (!Scene::init())
    {
        return false;
    }

    // light background
    auto background = LayerColor::create(Color4B(250, 248, 239, 255));
    this->addChild(background, -1);

    auto title = Label::createWithTTF("2048", "fonts/arial.ttf", 80);

    title->setTextColor(Color4B(119, 110, 101, 255));
    title->setPosition(Vec2(240, 480));

    this->addChild(title);

    // play button: opens the game
    auto playLabel = Label::createWithTTF("Play", "fonts/arial.ttf", 40);
    playLabel->setTextColor(Color4B(119, 110, 101, 255));

    auto playItem = MenuItemLabel::create(playLabel, [](Ref*) {
        Director::getInstance()->replaceScene(GameScene::createScene());
    });

    // Quit button closes the program
    auto quitLabel = Label::createWithTTF("Quit", "fonts/arial.ttf", 40);
    quitLabel->setTextColor(Color4B(119, 110, 101, 255));

    auto quitItem = MenuItemLabel::create(quitLabel, [](Ref*) {
        Director::getInstance()->end();
    });

    auto menu = Menu::create();

    // Continue button: only if there is a saved game
    if (SaveManager::hasSave())
    {
        auto continueLabel = Label::createWithTTF("Continue", "fonts/arial.ttf", 40);
        continueLabel->setTextColor(Color4B(119, 110, 101, 255));
        
        auto continueItem = MenuItemLabel::create(continueLabel, [](Ref*) {
        Director::getInstance()->replaceScene(GameScene::createContinueScene());
        });

        menu->addChild(continueItem);
    }

menu->addChild(playItem);

auto scoresLabel = Label::createWithTTF("Best Scores", "fonts/arial.ttf", 40);
scoresLabel->setTextColor(Color4B(119, 110, 101, 255));

auto scoresItem = MenuItemLabel::create(scoresLabel, [](Ref*) {
    Director::getInstance()->replaceScene(LeaderboardScene::createScene());
});
menu->addChild(scoresItem);

menu->addChild(quitItem);

    menu->alignItemsVerticallyWithPadding(30);
    menu->setPosition(Vec2(240, 280));
    
    this->addChild(menu);

    return true;
}