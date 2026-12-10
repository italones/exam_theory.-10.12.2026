#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cmath>    
#include <limits>   

using namespace std;


int RandInt(int min, int max) {
    if (min > max) swap(min, max);
    return min + rand() % (max - min + 1);
}


void game_crack_the_lock() {
    cout << "\n=== ИГРА: ВЗЛОМ ЗАМКА ===" << endl;
    cout << "Я загадал число от 1 до 100. У вас 7 попыток." << endl;

    int secretNumber = RandInt(1, 100);
    int attempts = 7;
    int gold = 0;
    bool win = false;

    for (int i = 0; i < attempts; ++i) {
        cout << "Попытка " << (i + 1) << "/" << attempts << ". Введите число: ";
        int guess;
        cin >> guess;

        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите число!" << endl;
            i--; 
            continue;
        }

       
        if (guess < 1 || guess > 100) {
            cout << "Число вне диапазона [1; 100]. Попытка не засчитана." << endl;
            i--; 
            continue;
        }

        if (guess == secretNumber) {
            win = true;
            gold = (attempts - i) * 10;
            cout << "ПОБЕДА! Вы угадали число " << secretNumber << "!" << endl;
            cout << "Вы получаете " << gold << " золота." << endl;
            break;
        } else if (guess < secretNumber) {
            cout << "Загаданное число БОЛЬШЕ." << endl;
        } else {
            cout << "Загаданное число МЕНЬШЕ." << endl;
        }
    }

    if (!win) {
        cout << "Вы проиграли. Загаданное число было: " << secretNumber << endl;
        cout << "Вы получаете 0 золота." << endl;
    }
}


int ChooseEnemyAction(int hp, int mana, int potions) {
    
    if (hp <= 25 && potions > 0) {
        return 1; // Лечиться
    }
    
    else if (mana >= 15) { 
        return 2; 
    }
    
    else if (RandInt(1, 100) <= 30) {
        return 3; 
    }
    
    else {
        return 4; 
    }
}

void demo_enemy_action() {
    cout << "\n=== ДЕМОНСТРАЦИЯ ИНТЕЛЛЕКТА ПРОТИВНИКА ===" << endl;
    int hp = 20, mana = 10, potions = 1;
    
    int action = ChooseEnemyAction(hp, mana, potions);
    
    cout << "Состояние: HP=" << hp << ", Мана=" << mana << ", Зелья=" << potions << endl;
    cout << "Действие: ";
    switch(action) {
        case 1: cout << "Лечиться" << endl; break;
        case 2: cout << "Магия" << endl; break;
        case 3: cout << "Блок" << endl; break;
        case 4: cout << "Атака" << endl; break;
    }

    
    hp = 50; mana = 20; potions = 0;
    action = ChooseEnemyAction(hp, mana, potions);
    cout << "\nСостояние: HP=" << hp << ", Мана=" << mana << ", Зелья=" << potions << endl;
    cout << "Действие: ";
    switch(action) {
        case 1: cout << "Лечиться" << endl; break;
        case 2: cout << "Магия" << endl; break;
        case 3: cout << "Блок" << endl; break;
        case 4: cout << "Атака" << endl; break;
    }
}


const int MAP_SIZE = 15;

void draw_map(char map[MAP_SIZE][MAP_SIZE]) {
    for (int i = 0; i < MAP_SIZE; ++i) {
        for (int j = 0; j < MAP_SIZE; ++j) {
            cout << map[i][j] << ' ';
        }
        cout << endl;
    }
}

void game_maze() {
    cout << "\n=== ИГРА: ЛАБИРИНТ ===" << endl;
    cout << "Управление: W (вверх), A (влево), S (вниз), D (вправо), Enter - подтвердить шаг." << endl;

    
    char map[MAP_SIZE][MAP_SIZE];
    for (int i = 0; i < MAP_SIZE; ++i)
        for (int j = 0; j < MAP_SIZE; ++j)
            map[i][j] = '.'; // Пустая клетка

    
    for (int i = 0; i < MAP_SIZE; ++i) {
        map[0][i] = '#'; map[MAP_SIZE - 1][i] = '#';
        map[i][0] = '#'; map[i][MAP_SIZE - 1] = '#';
    }

    
    for (int k = 0; k < 15; ++k) {
        int wx = RandInt(2, MAP_SIZE - 3);
        int wy = RandInt(2, MAP_SIZE - 3);
        map[wy][wx] = '#';
    }

    
    int px = 1, py = 1;
    int ex = MAP_SIZE - 2, ey = MAP_SIZE - 2;
    int cx = RandInt(5, 10), cy = RandInt(5, 10);

    map[py][px] = 'P';
    map[ey][ex] = 'E';
    if (map[cy][cx] == '.') map[cy][cx] = 'C';

    int steps = 0;

    while (true) {
        cout << "\nШагов сделано: " << steps << endl;
        draw_map(map);
        cout << "Ход (W/A/S/D + Enter): ";

        string input;
        cin >> input;
        char move = tolower(input[0]);
        
        int nx = px, ny = py;

        if (move == 'w') ny--;
        else if (move == 's') ny++;
        else if (move == 'a') nx--;
        else if (move == 'd') nx++;
        else {
            cout << "Неверная команда!" << endl;
            continue;
        }

        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        
        if (map[ny][nx] == '#') {
            cout << "Там стена!" << endl;
            continue;
        }

        
        map[py][px] = '.';
        px = nx; py = ny;
        steps++;

        
        if (map[py][px] == 'C') {
            cout << "Вы нашли сундук! +10 золота!" << endl;
        }

        
        if (map[py][px] == 'E') {
            map[py][px] = 'P';
            cout << "\nВЫ ВЫБРАЛИСЬ ИЗ ЛАБИРИНТА!" << endl;
            cout << "Всего шагов: " << steps << endl;
            break;
        }

        map[py][px] = 'P';
    }
}


int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(nullptr));

    int choice;
    do {
        cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << endl;
        cout << "1. Игра «Взлом замка»" << endl;
        cout << "2. Демонстрация интеллекта противника" << endl;
        cout << "3. Игра «Лабиринт»" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите пункт: ";
        cin >> choice;

        switch (choice) {
            case 1: game_crack_the_lock(); break;
            case 2: demo_enemy_action(); break;
            case 3: game_maze(); break;
            case 0: cout << "Выход..." << endl; break;
            default: cout << "Неверный выбор." << endl;
        }
    } while (choice != 0);

    return 0;
}