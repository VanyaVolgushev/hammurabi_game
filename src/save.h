#pragma once
#include <string>

struct SaveData {
    bool hasSave = false;
    int year = 1;
    int population = 100;
    int wheat = 2800;
    int acres = 1000;

    int starvedLastYear = 0;
    int newcomersLastYear = 0;
    bool plagueLastYear = false;
    int harvestedLastYear = 0;
    int harvestPerAcre = 0;
    int ratsAteLastYear = 0;
    int landPrice = 0;

    int allocatedFood = 0; 
    double totalDeathPercent = 0;
};

bool saveToFile(const SaveData& data, const std::string& filename);
bool loadFromFile(SaveData& data, const std::string& filename);