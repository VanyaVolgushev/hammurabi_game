#pragma once
#include "save.h"

class Game {
public:
    Game();
    void start();

private:
    SaveData state;
    void printReport();
    bool processTurn();
    void showFinalScore();

    bool askContinueOrExit();
    int askInt(const std::string& prompt);

    void computeYear();
};