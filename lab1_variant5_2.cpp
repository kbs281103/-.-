#include <iostream>
#include <omp.h>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    int ProcNum, ProcRank;
    
    cout << "=== Лабораторна робота 1: Основи OpenMP ===" << endl;
    cout << "Варіант 5" << endl << endl;
    
    cout << "Програма демонструє обмін повідомленнями між процесами." << endl;
    cout << "Кожен процес визначає свій ранг та передає його головному процесу." << endl << endl;
    
    // Перший запуск - 5 процесів
    int numThreads1 = 5;
    cout << "=== Запуск 1: " << numThreads1 << " процесів ===" << endl;
    
    omp_set_num_threads(numThreads1);
    
    #pragma omp parallel private(ProcRank)
    {
        ProcRank = omp_get_thread_num();
        ProcNum = omp_get_num_threads();
        
        // Головний потік виводить інформацію першим
        #pragma omp master
        {
            cout << "Головний процес (ранг " << ProcRank << ") запущено" << endl;
            cout << "Загальна кількість процесів: " << ProcNum << endl << endl;
            cout << "Процес з рангом " << ProcRank << " привітався" << endl;
        }
        
        // Інші потоки виводять свої повідомлення
        if(ProcRank != 0) {
            #pragma omp critical
            {
                cout << "Процес з рангом " << ProcRank << " привітався" << endl;
            }
        }
        
        #pragma omp barrier
    }
    
    cout << "\n=== Завершення запуску 1 ===" << endl << endl;
    
    cout << "Натисніть Enter для запуску з іншою кількістю процесів...";
    cin.get();
    
    // Другий запуск - 25 процесів
    int numThreads2 = 25;
    cout << "\n=== Запуск 2: " << numThreads2 << " процесів ===" << endl;
    
    omp_set_num_threads(numThreads2);
    
    #pragma omp parallel private(ProcRank)
    {
        ProcRank = omp_get_thread_num();
        ProcNum = omp_get_num_threads();
        
        #pragma omp master
        {
            cout << "Головний процес (ранг " << ProcRank << ") запущено" << endl;
            cout << "Загальна кількість процесів: " << ProcNum << endl << endl;
            cout << "Процес з рангом " << ProcRank << " привітався" << endl;
        }
        
        if(ProcRank != 0) {
            #pragma omp critical
            {
                cout << "Процес з рангом " << ProcRank << " привітався" << endl;
            }
        }
        
        #pragma omp barrier
    }
    
    cout << "\n=== Завершення запуску 2 ===" << endl << endl;
    
    // Висновки
    cout << "=== Висновки ===" << endl;
    cout << "Порядок появи повідомлень може відрізнятися при кожному запуску." << endl;
    cout << "Це залежить від планування потоків операційною системою." << endl;
    
    // ⭐ ВИПРАВЛЕННЯ: Додано паузу перед закриттям
    cout << "\n\n>>> Натисніть Enter для завершення програми...";
    cin.ignore();  // Очищає буфер
    cin.get();     // Чекає на Enter
    
    return 0;
}
