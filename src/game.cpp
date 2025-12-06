#include "game.h"
#include "save.h"
#include <iostream>
#include <random>
#include <cmath>

using std::cout;
using std::cin;
using std::string;

static std::mt19937 rng(std::random_device{}());

Game::Game() {
    // Попытка загрузки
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
            // Сохраняемся
            state.hasSave = true;
            saveToFile(state, "save.txt");
            cout << "Игра сохранена. Спокойной ночи, властитель.\n";
            return;
        }

        printReport();
        if (!processTurn()) {
            cout << "Люди устроили бунт и уже у ворот, мой повелитель. Ваши дни сочтены.\n";
            std::remove("save.txt");
            return;
        }

        computeYear();
        state.year++;
    }

    // Игра завершена
    cout << "\n10 лет правления окончены!\n";
    std::remove("save.txt"); // удаляем сохранение по успешному завершению
}

bool Game::askContinueOrExit() {
    cout << "\nНажмите Enter чтобы продолжить раунд, или q + Enter чтобы выйти: ";
    string s; 
    std::getline(cin >> std::ws, s);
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

    // Цена земли генерируется перед покупкой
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
    // Купить землю
    while (true) {
        int buy = askInt("Сколько акров велите купить? ");

        if (buy < 0) {
            cout << "Мой властитель, помилуйте, нельзя купить отрицательное количество!\n";
            continue;
        }
        if (buy * state.landPrice > state.wheat) {
            cout << "Помилуйте, мой господин. У нас недостаточно пшеницы, только " << state.wheat << " бушелей.\n";
            continue;
        }

        state.wheat -= buy * state.landPrice;
        state.acres += buy;
        break;
    }

    // Продать землю
    while (true) {
        int sell = askInt("Сколько акров велите продать? ");

        if (sell < 0) {
            cout << "Помилуйте, властитель! Нельзя продать отрицательное количество.\n";
            continue;
        }
        if (sell > state.acres) {
            cout << "О, мой властитель, пощадите! У нас только " << state.acres << " акров.\n";
            continue;
        }

        state.acres -= sell;
        state.wheat += sell * state.landPrice;
        break;
    }

    // Еда
    int food;
    while (true) {
        food = askInt("Сколько пшеницы съесть? ");
        if (food < 0) {
            cout << "Помилуйте, мой господин, люди не могут съесть отрицательное количество.\n";
            continue;
        }
        if (food > state.wheat) {
            cout << "Недостаточно пшеницы. У нас " << state.wheat << " бушелей.\n";
            continue;
        }
        break;
    }
    state.wheat -= food;

    // Засев
    int plant;
    while (true) {
        plant = askInt("Сколько акров засеять? ");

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
                 << "У нас " << state.population << " человек.\n";
            continue;
        }
        int needed = plant / 2;
        if (needed > state.wheat) {
            cout << "Недостаточно пшеницы для семян. Нужно " << needed
                 << ", а есть " << state.wheat << ".\n";
            continue;
        }

        state.wheat -= needed;
        break;
    }

    // Урожай
    state.harvestPerAcre = 1 + (rng() % 6);
    state.harvestedLastYear = plant * state.harvestPerAcre;
    state.wheat += state.harvestedLastYear;

    return true;
}

void Game::computeYear() {
    // Крысы
    int maxRats = state.wheat * 0.07;
    state.ratsAteLastYear = (maxRats > 0 ? rng() % (maxRats + 1) : 0);
    state.wheat -= state.ratsAteLastYear;

    // Смерть от голода
    int foodNeeded = state.population * 20;
    int fed = foodNeeded <= 0 ? 0 : foodNeeded;
    int starving = 0;

    if (true) { // starvation check already computed using how much "food" player gave
        // food already subtracted earlier from wheat; fed = food/20
    }

    int fedPeople = fed / 20;
    starving = state.population - fedPeople;
    if (starving < 0) starving = 0;

    state.starvedLastYear = starving;
    state.population -= starving;

    if (state.population < 0) state.population = 0;

    // Если умерло >45%
    if (state.starvedLastYear > 0.45 * (state.population + state.starvedLastYear)) {
        cout << "Ваша халатность привела к массовому голоду! Народ поднял бунт!\n";
        exit(0);
    }

    // Новые жители
    int newcomers = state.starvedLastYear / 2 +
                    (5 - state.harvestPerAcre) * state.wheat / 600 + 1;
    if (newcomers < 0) newcomers = 0;
    if (newcomers > 50) newcomers = 50;

    state.newcomersLastYear = newcomers;
    state.population += newcomers;

    // Чума (15%)
    std::uniform_int_distribution<int> plagueDist(1, 100);
    state.plagueLastYear = (plagueDist(rng) <= 15);

    if (state.plagueLastYear) {
        state.population /= 2;
    }

    // Сохраняем после успешного года
    state.hasSave = true;
    saveToFile(state, "save.txt");
}
