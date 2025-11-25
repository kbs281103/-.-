#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

#ifdef _WIN32
    #include <windows.h>
    #define CLEAR_SCREEN "cls"
#else
    #define CLEAR_SCREEN "clear"
#endif

using namespace std;

class GameOfLife {
private:
    int rows;
    int cols;
    vector<vector<int>> grid;
    vector<vector<int>> nextGrid;
    int generation;
    bool running;
    
    // Підрахунок сусідів
    int countNeighbors(int row, int col) {
        int count = 0;
        for(int i = -1; i <= 1; i++) {
            for(int j = -1; j <= 1; j++) {
                if(i == 0 && j == 0) continue;
                
                int newRow = row + i;
                int newCol = col + j;
                
                if(newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) {
                    count += grid[newRow][newCol];
                }
            }
        }
        return count;
    }
    
public:
    GameOfLife(int r, int c) : rows(r), cols(c), generation(0), running(true) {
        grid.resize(rows, vector<int>(cols, 0));
        nextGrid.resize(rows, vector<int>(cols, 0));
    }
    
    // Випадкова популяція
    void randomInit(int density = 30) {
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                grid[i][j] = (rand() % 100 < density) ? 1 : 0;
            }
        }
    }
    
    // Ручне введення
    void manualInit() {
        int numCells;
        cout << "Введіть кількість живих клітин: ";
        cin >> numCells;
        
        if(numCells > rows * cols) {
            cout << "Забагато клітин! Встановлено максимум." << endl;
            numCells = rows * cols;
        }
        
        cout << "Введіть координати (рядок стовпець):" << endl;
        cout << "Рядки: 1-" << rows << ", Стовпці: 1-" << cols << endl;
        
        for(int i = 0; i < numCells; i++) {
            int row, col;
            cout << "Клітина " << i+1 << ": ";
            cin >> row >> col;
            
            row--;
            col--;
            
            if(row >= 0 && row < rows && col >= 0 && col < cols) {
                grid[row][col] = 1;
            } else {
                cout << "Поза межами! Спробуйте ще раз." << endl;
                i--;
            }
        }
    }
    
    // Завантаження патернів
    void loadPattern(int pattern) {
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                grid[i][j] = 0;
            }
        }
        
        int centerRow = rows / 2;
        int centerCol = cols / 2;
        
        switch(pattern) {
            case 1: // Glider
                if(centerRow >= 2 && centerCol >= 2 && centerRow < rows-1 && centerCol < cols-1) {
                    grid[centerRow-1][centerCol] = 1;
                    grid[centerRow][centerCol+1] = 1;
                    grid[centerRow+1][centerCol-1] = 1;
                    grid[centerRow+1][centerCol] = 1;
                    grid[centerRow+1][centerCol+1] = 1;
                }
                break;
                
            case 2: // Blinker
                if(centerRow >= 1 && centerRow < rows-1) {
                    grid[centerRow-1][centerCol] = 1;
                    grid[centerRow][centerCol] = 1;
                    grid[centerRow+1][centerCol] = 1;
                }
                break;
                
            case 3: // Toad
                if(centerRow >= 1 && centerRow < rows-1 && centerCol >= 2 && centerCol < cols-1) {
                    grid[centerRow][centerCol] = 1;
                    grid[centerRow][centerCol+1] = 1;
                    grid[centerRow][centerCol+2] = 1;
                    grid[centerRow+1][centerCol-1] = 1;
                    grid[centerRow+1][centerCol] = 1;
                    grid[centerRow+1][centerCol+1] = 1;
                }
                break;
        }
    }
    
    // Оновлення стану
    void update() {
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                int neighbors = countNeighbors(i, j);
                
                if(grid[i][j] == 1) {
                    if(neighbors < 2) {
                        nextGrid[i][j] = 0; // Гине від ізоляції
                    } else if(neighbors == 2 || neighbors == 3) {
                        nextGrid[i][j] = 1; // Виживає
                    } else {
                        nextGrid[i][j] = 0; // Гине від перенаселення
                    }
                } else {
                    if(neighbors == 3) {
                        nextGrid[i][j] = 1; // Народження
                    } else {
                        nextGrid[i][j] = 0;
                    }
                }
            }
        }
        
        grid = nextGrid;
        generation++;
    }
    
    // Відображення
    void display() {
        system(CLEAR_SCREEN);
        
        cout << "=== Гра LIFE - Покоління: " << generation << " ===" << endl;
        cout << "Живих клітин: " << countAliveCells() << endl << endl;
        
        cout << "+";
        for(int j = 0; j < cols; j++) cout << "-";
        cout << "+" << endl;
        
        for(int i = 0; i < rows; i++) {
            cout << "|";
            for(int j = 0; j < cols; j++) {
                cout << (grid[i][j] ? "#" : " ");
            }
            cout << "|" << endl;
        }
        
        cout << "+";
        for(int j = 0; j < cols; j++) cout << "-";
        cout << "+" << endl;
        
        cout << "\nНатисніть Ctrl+C для зупинки" << endl;
    }
    
    int countAliveCells() {
        int count = 0;
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                count += grid[i][j];
            }
        }
        return count;
    }
    
    bool isExtinct() {
        return countAliveCells() == 0;
    }
    
    // Запуск симуляції
    void run(int delay = 500) {
        while(running) {
            display();
            
            if(isExtinct()) {
                cout << "\nВся популяція загинула!" << endl;
                break;
            }
            
            update();
            this_thread::sleep_for(chrono::milliseconds(delay));
        }
    }
    
    void stop() {
        running = false;
    }
};

int main() {
    srand(time(0));
    
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int rows, cols;
    int initChoice;
    int delay;
    
    cout << "=== Лабораторна робота 5: Гра LIFE ===" << endl;
    cout << "Варіант 5" << endl << endl;
    
    // Введення розмірів
    while(true) {
        cout << "Введіть висоту поля (10-50): ";
        cin >> rows;
        if(cin.fail() || rows < 10 || rows > 50) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Введіть число від 10 до 50." << endl;
        } else {
            break;
        }
    }
    
    while(true) {
        cout << "Введіть ширину поля (10-80): ";
        cin >> cols;
        if(cin.fail() || cols < 10 || cols > 80) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Введіть число від 10 до 80." << endl;
        } else {
            break;
        }
    }
    
    GameOfLife game(rows, cols);
    
    // Вибір ініціалізації
    cout << "\nОберіть спосіб ініціалізації:" << endl;
    cout << "1 - Випадкова популяція" << endl;
    cout << "2 - Ручне введення" << endl;
    cout << "3 - Патерн Glider" << endl;
    cout << "4 - Патерн Blinker" << endl;
    cout << "5 - Патерн Toad" << endl;
    
    while(true) {
        cout << "Ваш вибір: ";
        cin >> initChoice;
        if(cin.fail() || initChoice < 1 || initChoice > 5) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Оберіть від 1 до 5." << endl;
        } else {
            break;
        }
    }
    
    switch(initChoice) {
        case 1:
            {
                int density;
                cout << "Введіть щільність (10-50%): ";
                cin >> density;
                if(density < 10) density = 10;
                if(density > 50) density = 50;
                game.randomInit(density);
            }
            break;
        case 2:
            game.manualInit();
            break;
        case 3:
            game.loadPattern(1);
            break;
        case 4:
            game.loadPattern(2);
            break;
        case 5:
            game.loadPattern(3);
            break;
    }
    
    // Затримка
    cout << "\nВведіть затримку (100-2000 мс): ";
    cin >> delay;
    if(delay < 100) delay = 100;
    if(delay > 2000) delay = 2000;
    
    cout << "\nПравила гри:" << endl;
    cout << "- Клітина з 2-3 сусідами виживає" << endl;
    cout << "- Клітина з <2 сусідами гине (ізоляція)" << endl;
    cout << "- Клітина з >3 сусідами гине (перенаселення)" << endl;
    cout << "- Мертва клітина з 3 сусідами оживає" << endl << endl;
    
    cout << "Натисніть Enter для початку...";
    cin.ignore();
    cin.get();
    
    game.run(delay);
    
    cout << "\nГру завершено!" << endl;
    
    // ⭐ ВИПРАВЛЕННЯ: Додано паузу перед закриттям
    cout << "\n>>> Натисніть Enter для завершення програми...";
    cin.ignore();
    cin.get();
    
    return 0;
}
