#include "game.h"
#include "save.h"
#include <iostream>
#include <random>
#include <cmath>
#include <cstdio>

using std::cout;
using std::cin;
using std::string;

static std::mt19937 rng(std::random_device{}());

Game::Game() {
    SaveData loaded;
    if (loadFromFile(loaded, "save.txt") && loaded.hasSave) {
        cout << "Обнаружено сохранение. Продолжить? (y/n): ";
        char c;
        cin >> c;
        if (c == 'y' || c == 'Y') {
            state = loaded;
        }
    }
}

void Game::start() {
    while (state.year <= 10) {
        if (!askContinueOrExit()) {
            state.hasSave = true;
            saveToFile(state, "save.txt");
            cout << "Игра сохранена. Спокойной ночи, властитель.\n";
            return;
        }

        printReport();
        if (!processTurn()) {
            return;
        }

        computeYear();
        
        state.year++;
    }

    showFinalScore();
    std::remove("save.txt"); 
}

bool Game::askContinueOrExit() {
    if (cin.peek() == '\n') cin.ignore();
    
    cout << "\nНажмите Enter чтобы продолжить раунд, или q + Enter чтобы выйти: ";
    string s; 
    std::getline(cin, s);
    return !(s == "q" || s == "Q");
}

void Game::printReport() {
    cout << "\nМой повелитель, соизволь поведать тебе\n";
    cout << "Год: " << state.year << "\n";

    if (state.starvedLastYear > 0)
        cout << state.starvedLastYear << " человек умерли с голоду\n";
    if (state.newcomersLastYear > 0)
        cout << state.newcomersLastYear << " человек прибыли в город\n";
    if (state.plagueLastYear)
        cout << "Чума унесла половину населения!\n";

    cout << "Население: " << state.population << "\n";
    cout << "Собрано пшеницы: " << state.harvestedLastYear
         << " (" << state.harvestPerAcre << " с акра)\n";
    cout << "Крысы уничтожили: " << state.ratsAteLastYear << "\n";
    cout << "Пшеницы в амбарах: " << state.wheat << "\n";
    cout << "Земли у города: " << state.acres << " акров\n";

    std::uniform_int_distribution<int> landPriceDist(17, 26);
    state.landPrice = landPriceDist(rng);
    cout << "Цена земли: " << state.landPrice << " бушелей за акр\n";
}

int Game::askInt(const string& prompt) {
    cout << prompt;
    int v;
    while (!(cin >> v)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Введите число: ";
    }
    return v;
}

bool Game::processTurn() {
    cout << "Что пожелаешь, повелитель?\n";

    while (true) {
        int buy = askInt("Сколько акров повелеваешь купить? ");
        if (buy < 0) {
            cout << "Нельзя купить отрицательное количество!\n";
            continue;
        }
        if (buy * state.landPrice > state.wheat) {
            cout << "У нас недостаточно пшеницы, повелитель! Только " << state.wheat << " бушелей.\n";
            continue;
        }
        state.wheat -= buy * state.landPrice;
        state.acres += buy;
        break;
    }

    while (true) {
        int sell = askInt("Сколько акров повелеваешь продать? ");
        if (sell < 0) {
            cout << "Нельзя продать отрицательное количество.\n";
            continue;
        }
        if (sell > state.acres) {
            cout << "У нас только " << state.acres << " акров.\n";
            continue;
        }
        state.acres -= sell;
        state.wheat += sell * state.landPrice;
        break;
    }

    while (true) {
        int food = askInt("Сколько бушелей пшеницы повелеваешь съесть? ");
        if (food < 0) {
            cout << "Люди не могут съесть отрицательное количество.\n";
            continue;
        }
        if (food > state.wheat) {
            cout << "Недостаточно пшеницы. У нас " << state.wheat << " бушелей.\n";
            continue;
        }
        state.allocatedFood = food;
        state.wheat -= food;
        break;
    }

    while (true) {
        int plant = askInt("Сколько акров повелеваешь засеять? ");
        if (plant < 0) {
            cout << "Нельзя засеять отрицательное количество.\n";
            continue;
        }
        if (plant > state.acres) {
            cout << "У нас только " << state.acres << " акров.\n";
            continue;
        }
        if (plant > state.population * 10) {
            cout << "Нам не хватит рабочих рук! "
                 << "У нас " << state.population << " человек (макс " << state.population * 10 << " акров).\n";
            continue;
        }

        int needed = (int)std::ceil(plant * 0.5); 
        
        if (needed > state.wheat) {
            cout << "Недостаточно пшеницы для семян. Нужно " << needed
                 << ", а есть " << state.wheat << ".\n";
            continue;
        }

        state.wheat -= needed;
        

        state.harvestPerAcre = 1 + (rng() % 6);
        state.harvestedLastYear = plant * state.harvestPerAcre;

        state.wheat += state.harvestedLastYear;
        break;
    }

    return true;
}

void Game::computeYear() {

    double ratRate = std::uniform_real_distribution<double>(0.0, 0.07)(rng);
    state.ratsAteLastYear = (int)(state.wheat * ratRate);
    state.wheat -= state.ratsAteLastYear;

    int peopleFed = state.allocatedFood / 20;
    int starved = state.population - peopleFed;
    
    if (starved < 0) starved = 0;
    
    double percentDied = (double)starved / (double)state.population;
    
    state.starvedLastYear = starved;
    
    state.totalDeathPercent += percentDied;

    if (percentDied > 0.45) {
        cout << "\nВаша халатность привела к массовому голоду! " << starved << " человек умерло.\n";
        cout << "Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас из города.\n";
        cout << "Игра окончена.\n";
        std::remove("save.txt");
        exit(0); 
    }
    
    state.population -= starved;

    if (state.population <= 0) {
        cout << "\nВсе население вымерло. Город пуст.\n";
        std::remove("save.txt");
        exit(0);
    }

    double term1 = state.starvedLastYear / 2.0;
    double term2 = (5.0 - state.harvestPerAcre) * state.wheat / 600.0;
    int newcomers = (int)(term1 + term2 + 1);

    if (newcomers < 0) newcomers = 0;
    if (newcomers > 50) newcomers = 50;

    state.newcomersLastYear = newcomers;
    state.population += newcomers;

    std::uniform_int_distribution<int> plagueDist(1, 100);
    bool plague = (plagueDist(rng) <= 15);
    state.plagueLastYear = plague;
    
    if (plague) {
        state.population /= 2;
    }
}

void Game::showFinalScore() {
    cout << "\n============================================\n";
    cout << "10 лет вашего правления подошли к концу.\n";
    
    double P = (state.totalDeathPercent / 10.0) * 100.0;
    
    double L = (state.population > 0) ? (double)state.acres / state.population : 0;

    cout << "Среднегодовой процент умерших от голода (P): " << P << "%\n";
    cout << "Количество акров земли на одного жителя (L): " << L << "\n";
    cout << "Ваша оценка: ";

    if (P > 33.0 && L < 7.0) {
        cout << "ПЛОХО\n";
        cout << "«Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас из города. "
             << "Теперь вы вынуждены влачить жалкое существование в изгнании»\n";
    }
    else if (P > 10.0 && L < 9.0) {
        cout << "УДОВЛЕТВОРИТЕЛЬНО\n";
        cout << "«Вы правили железной рукой, подобно Нерону и Ивану Грозному. "
             << "Народ вздохнул с облегчением, и никто больше не желает видеть вас правителем»\n";
    }
    else if (P > 3.0 && L < 10.0) {
        cout << "ХОРОШО\n";
        cout << "«Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, "
             << "но многие хотели бы увидеть вас во главе города снова»\n";
    }
    else {
        cout << "ОТЛИЧНО\n";
        cout << "«Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше»\n";
    }
    cout << "============================================\n";
}