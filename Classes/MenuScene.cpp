#include "MenuScene.h"

#include "GameScene.h"
#include "LeaderboardScene.h"
#include "SaveManager.h"
#include "model/Level.h"

USING_NS_CC;

namespace
{

// createsmenu button with the given text and action
MenuItemLabel* createButton(const std::string& text, const ccMenuCallback& action)
{
    auto label = Label::createWithTTF(text, "fonts/arial.ttf", 40);
    label->setTextColor(Color4B(119, 110, 101, 255));
    return MenuItemLabel::create(label, action);
}
}  // namespace

Scene* MenuScene::createScene() { return MenuScene::create(); }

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
    title->setPosition(Vec2(240, 540));

    this->addChild(title);

    // play button: opens the game
    auto playItem = createButton(
        "Play", [](Ref*) { Director::getInstance()->replaceScene(GameScene::createScene()); });

    // Quit button closes the program
    auto quitItem = createButton("Quit", [](Ref*) { Director::getInstance()->end(); });

    auto menu = Menu::create();

    // Continue button: only if there is a saved game
    if (SaveManager::hasSave())
    {
        auto continueItem = createButton(
            "Continue",
            [](Ref*) { Director::getInstance()->replaceScene(GameScene::createContinueScene()); });
        menu->addChild(continueItem);
    }

    menu->addChild(playItem);

    // one button for each challenge level
    for (const Level& level : builtInLevels())
    {
        auto levelItem = createButton(
            "Challenge: " + level.name, [level](Ref*)
            { Director::getInstance()->replaceScene(GameScene::createChallengeScene(level)); });
        menu->addChild(levelItem);
    }

    // Best Scores button: opens the leaderboard
    auto scoresItem =
        createButton("Best Scores", [](Ref*)
                     { Director::getInstance()->replaceScene(LeaderboardScene::createScene()); });
    menu->addChild(scoresItem);

    menu->addChild(quitItem);

    menu->alignItemsVerticallyWithPadding(20);
    menu->setPosition(Vec2(240, 240));
    this->addChild(menu);

    return true;
}