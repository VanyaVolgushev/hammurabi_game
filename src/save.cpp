#include "save.h"
#include <fstream>

bool saveToFile(const SaveData& data, const std::string& filename) {
    std::ofstream out(filename);
    if (!out) return false;

    out << data.hasSave << " " << data.year << " "
        << data.population << " "
        << data.wheat << " "
        << data.acres << " "
        << data.starvedLastYear << " "
        << data.newcomersLastYear << " "
        << data.plagueLastYear << " "
        << data.harvestedLastYear << " "
        << data.harvestPerAcre << " "
        << data.ratsAteLastYear << " "
        << data.landPrice << " "
        << data.allocatedFood << " "
        << data.totalDeathPercent << "\n";

    return true;
}

bool loadFromFile(SaveData& data, const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;

    in >> data.hasSave
       >> data.year
       >> data.population
       >> data.wheat
       >> data.acres
       >> data.starvedLastYear
       >> data.newcomersLastYear
       >> data.plagueLastYear
       >> data.harvestedLastYear
       >> data.harvestPerAcre
       >> data.ratsAteLastYear
       >> data.landPrice
       >> data.allocatedFood
       >> data.totalDeathPercent;

    return true;
}