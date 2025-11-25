#include <iostream>
#include <vector>
#include <omp.h>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

// Знаходження максимального елементу масиву X
double findMaxX(const vector<double>& X) {
    double maxVal = X[0];
    
    #pragma omp parallel for reduction(max:maxVal)
    for(size_t i = 0; i < X.size(); i++) {
        if(X[i] > maxVal) {
            maxVal = X[i];
        }
    }
    
    return maxVal;
}

// Знаходження максимального елементу масиву Y
double findMaxY(const vector<double>& Y) {
    double maxVal = Y[0];
    
    #pragma omp parallel for reduction(max:maxVal)
    for(size_t i = 0; i < Y.size(); i++) {
        if(Y[i] > maxVal) {
            maxVal = Y[i];
        }
    }
    
    return maxVal;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    srand(time(0));
    
    int choice;
    
    cout << "=== Лабораторна робота 2: Розпаралелювання коду ===" << endl;
    cout << "Варіант 5" << endl << endl;
    
    cout << "Завдання: Дано масиви Xi (i=1,...,10) та Yj (j=1,2,...,15)." << endl;
    cout << "Знайти максимальні елементи масивів Xmax та Ymax." << endl;
    cout << "Визначити, який елемент більше Xmax чи Ymax." << endl << endl;
    
    // Розміри масивів згідно варіанту 5
    const int sizeX = 10;
    const int sizeY = 15;
    
    vector<double> X(sizeX);
    vector<double> Y(sizeY);
    
    // Вибір способу заповнення
    cout << "Оберіть спосіб заповнення масивів:" << endl;
    cout << "1 - Генерувати випадкові числа (від -100 до 100)" << endl;
    cout << "2 - Ввести елементи вручну" << endl;
    
    while(true) {
        cout << "Ваш вибір: ";
        cin >> choice;
        if(cin.fail() || (choice != 1 && choice != 2)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Оберіть 1 або 2." << endl;
        } else {
            break;
        }
    }
    
    if(choice == 1) {
        // Генерація випадкових чисел
        cout << "\nГенерація масиву X (розмір 10):" << endl;
        for(int i = 0; i < sizeX; i++) {
            X[i] = (rand() % 20001 - 10000) / 100.0;
        }
        
        cout << "Генерація масиву Y (розмір 15):" << endl;
        for(int i = 0; i < sizeY; i++) {
            Y[i] = (rand() % 20001 - 10000) / 100.0;
        }
        cout << "Масиви згенеровано." << endl;
    } else {
        // Ручне введення масиву X
        cout << "\nВведіть елементи масиву X (10 елементів):" << endl;
        for(int i = 0; i < sizeX; i++) {
            while(true) {
                cout << "X[" << i+1 << "] = ";
                cin >> X[i];
                if(cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Помилка! Введіть число." << endl;
                } else {
                    break;
                }
            }
        }
        
        // Ручне введення масиву Y
        cout << "\nВведіть елементи масиву Y (15 елементів):" << endl;
        for(int i = 0; i < sizeY; i++) {
            while(true) {
                cout << "Y[" << i+1 << "] = ";
                cin >> Y[i];
                if(cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Помилка! Введіть число." << endl;
                } else {
                    break;
                }
            }
        }
    }
    
    // Виведення масиву X
    cout << "\n=== Масив X (10 елементів) ===" << endl;
    for(int i = 0; i < sizeX; i++) {
        cout << fixed << setprecision(2) << setw(8) << X[i];
        if((i + 1) % 5 == 0) cout << endl;
    }
    if(sizeX % 5 != 0) cout << endl;
    
    // Виведення масиву Y
    cout << "\n=== Масив Y (15 елементів) ===" << endl;
    for(int i = 0; i < sizeY; i++) {
        cout << fixed << setprecision(2) << setw(8) << Y[i];
        if((i + 1) % 5 == 0) cout << endl;
    }
    if(sizeY % 5 != 0) cout << endl;
    
    cout << "\n=== Початок обчислень ===" << endl;
    
    double Xmax = 0, Ymax = 0;
    
    // Паралельні секції для обчислень
    #pragma omp parallel sections
    {
        #pragma omp section
        {
            cout << "Потік " << omp_get_thread_num() 
                 << " шукає максимум масиву X..." << endl;
            Xmax = findMaxX(X);
        }
        
        #pragma omp section
        {
            cout << "Потік " << omp_get_thread_num() 
                 << " шукає максимум масиву Y..." << endl;
            Ymax = findMaxY(Y);
        }
    }
    
    // Результати
    cout << "\n=== РЕЗУЛЬТАТИ ===" << endl;
    cout << "Максимальний елемент масиву X (Xmax): " << fixed << setprecision(4) << Xmax << endl;
    cout << "Максимальний елемент масиву Y (Ymax): " << fixed << setprecision(4) << Ymax << endl;
    
    // Порівняння
    cout << "\n=== ПОРІВНЯННЯ ===" << endl;
    if(Xmax > Ymax) {
        cout << "Xmax більше за Ymax" << endl;
        cout << "Xmax - Ymax = " << (Xmax - Ymax) << endl;
    } else if(Xmax < Ymax) {
        cout << "Ymax більше за Xmax" << endl;
        cout << "Ymax - Xmax = " << (Ymax - Xmax) << endl;
    } else {
        cout << "Xmax дорівнює Ymax" << endl;
    }
    
    // ⭐ ВИПРАВЛЕННЯ: Додано паузу перед закриттям
    cout << "\n\n>>> Натисніть Enter для завершення програми...";
    cin.ignore();  // Очищає буфер
    cin.get();     // Чекає на Enter
    
    return 0;
}
