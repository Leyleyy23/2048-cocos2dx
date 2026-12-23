#pragma once

#include <string>
#include "model/ClassicGame.h"

//stores the unfinished classic game in file
class SaveManager 
{
    
public:

    static void saveGame(const ClassicGame& game);

     //false if there is no valid save
    static bool loadGame(ClassicGame& game);
    static bool hasSave();

    static void deleteSave();

private:
    static std::string filePath();
};