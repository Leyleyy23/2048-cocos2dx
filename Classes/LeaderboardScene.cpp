#include "LeaderboardScene.h"
#include "GameScene.h"
#include "SaveManager.h"
#include "Leaderboard.h"
#include "MenuScene.h"

USING_NS_CC;

Scene* LeaderboardScene::createScene()
{
    return LeaderboardScene::create();
}

bool LeaderboardScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    // light background
    auto background = LayerColor::create(Color4B(250, 248, 239, 255));
    this->addChild(background, -1);

    // the title
    auto title = Label::createWithTTF("Best Scores", "fonts/arial.ttf", 48);
    title->setTextColor(Color4B(119, 110, 101, 255));
    title->setPosition(Vec2(240, 580));
    this->addChild(title);

    //  only one button, back to the menu
    auto backLabel = Label::createWithTTF("Back", "fonts/arial.ttf", 40);
    backLabel->setTextColor(Color4B(119, 110, 101, 255));
    auto backItem = MenuItemLabel::create(backLabel, [](Ref*) {
        Director::getInstance()->replaceScene(MenuScene::createScene());
    });
    auto menu = Menu::create(backItem, nullptr);
    menu->setPosition(Vec2(240, 60));
    this->addChild(menu);

    //  the list of scores
    std::vector<int> scores = Leaderboard::topScores();
    std::string text = scores.empty() ? "No finished games yet" : "";
    for (std::size_t i = 0; i < scores.size(); ++i)
    {
        text += std::to_string(i + 1) + ".   " + std::to_string(scores.at(i)) + "\n";
    }

    auto list = Label::createWithTTF(text, "fonts/arial.ttf", 28);
    list->setTextColor(Color4B(119, 110, 101, 255));
    list->setPosition(Vec2(240, 320));
    this->addChild(list);

    return true;
}