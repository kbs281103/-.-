#include <iostream>
#include <iomanip>
#include <cmath>
#include <omp.h>
#include <windows.h>

using namespace std;

// Обчислення інтегралу методом прямокутників
// Інтеграл: від -π/2 до π/2 (dx / (1 + cos(x)))
double calculateIntegralRectangles(int intervals) {
    const double a = -M_PI / 2.0;
    const double b = M_PI / 2.0;
    double h = (b - a) / intervals;
    double integral = 0.0;
    
    cout << "\nОбчислення методом прямокутників..." << endl;
    cout << "Межі: [" << a << ", " << b << "]" << endl;
    cout << "Інтервалів: " << intervals << endl;
    cout << "Крок h = " << h << endl;
    
    // Паралельне обчислення
    #pragma omp parallel for reduction(+:integral)
    for(int j = 0; j < intervals; j++) {
        double x = a + (j + 0.5) * h;
        double fx = 1.0 / (1.0 + cos(x));
        integral += fx;
        
        if(j < 5) {
            #pragma omp critical
            {
                cout << "Потік " << omp_get_thread_num() 
                     << " обробляє j=" << j << endl;
            }
        }
    }
    
    integral *= h;
    
    return integral;
}

// Аналітичний розв'язок (первісна tan(x/2))
double calculateIntegralAnalytical() {
    const double a = -M_PI / 2.0;
    const double b = M_PI / 2.0;
    
    cout << "\nАналітичний метод..." << endl;
    
    double F_b = tan(b / 2.0);
    double F_a = tan(a / 2.0);
    
    cout << "F(π/2) - F(-π/2) = " << F_b << " - (" << F_a << ")" << endl;
    
    return F_b - F_a;
}

int main() {
	
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

    unsigned int intervals;
    int numThreads;
    
    cout << "=== Лабораторна робота 3: Обчислення інтегралів ===" << endl;
    cout << "Варіант 5" << endl << endl;
    
    cout << "Інтеграл від -π/2 до π/2: dx / (1 + cos(x))" << endl << endl;
    
    // Введення параметрів
    while(true) {
        cout << "Введіть кількість інтервалів (100-10000000): ";
        cin >> intervals;
        if(cin.fail() || intervals < 100) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Введіть число >= 100." << endl;
        } else {
            break;
        }
    }
    
    while(true) {
        cout << "Введіть кількість потоків (1-16): ";
        cin >> numThreads;
        if(cin.fail() || numThreads < 1 || numThreads > 16) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Введіть число від 1 до 16." << endl;
        } else {
            break;
        }
    }
    
    omp_set_num_threads(numThreads);
    cout << "\nВстановлено потоків: " << numThreads << endl;
    
    // Обчислення
    double startTime = omp_get_wtime();
    double resultNum = calculateIntegralRectangles(intervals);
    double endTime = omp_get_wtime();
    double calcTime = endTime - startTime;
    
    double resultAnalytical = calculateIntegralAnalytical();
    
    // Результати
    cout << "\n=== РЕЗУЛЬТАТИ ===" << endl;
    cout << fixed << setprecision(10);
    cout << "Чисельний метод:  " << resultNum << endl;
    cout << "Аналітичний метод: " << resultAnalytical << endl;
    
    // Похибка
    double error = resultNum - resultAnalytical;
    double relError = (error / resultAnalytical) * 100.0;
    
    cout << "\n=== ПОХИБКА ===" << endl;
    cout << "Абсолютна: " << error << endl;
    cout << "Відносна:  " << relError << " %" << endl;
    
    // Час виконання
    cout << "\n=== ЧАС ВИКОНАННЯ ===" << endl;
    cout << "Час: " << fixed << setprecision(6) << calcTime << " сек" << endl;
    cout << "Обчислень/сек: " << scientific << setprecision(2) 
         << (intervals / calcTime) << endl;
    
    // ⭐ ВИПРАВЛЕННЯ: Додано паузу перед закриттям
    cout << "\n\n>>> Натисніть Enter для завершення програми...";
    cin.ignore();  // Очищає буфер
    cin.get();     // Чекає на Enter
    
    return 0;
}
