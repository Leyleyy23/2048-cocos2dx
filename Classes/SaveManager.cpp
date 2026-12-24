#include "SaveManager.h"

#include <fstream>

#include "cocos2d.h"

std::string SaveManager::filePath()
{
    return cocos2d::FileUtils::getInstance()->getWritablePath() + "classic_save.txt";
}

void SaveManager::saveGame(const ClassicGame& game)
{
    std::ofstream file(filePath());
    game.save(file);
}

bool SaveManager::loadGame(ClassicGame& game)
{
    std::ifstream file(filePath());
    return game.load(file);  // also false if the file does not exist
}

bool SaveManager::hasSave() { return cocos2d::FileUtils::getInstance()->isFileExist(filePath()); }

void SaveManager::deleteSave()
{
    if (hasSave())
    {
        cocos2d::FileUtils::getInstance()->removeFile(filePath());
    }
}