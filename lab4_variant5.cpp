#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <windows.h>
#include <limits>

using namespace std;

// Функції для виведення
void printVector(const vector<double>& v, const string& name) {
    cout << name << " = [";
    for(size_t i = 0; i < v.size(); i++) {
        cout << fixed << setprecision(3) << v[i];
        if(i < v.size()-1) cout << ", ";
    }
    cout << "]" << endl;
}

void printMatrix(const vector<vector<double>>& M, const string& name) {
    cout << name << " = " << endl;
    for(const auto& row : M) {
        cout << "[ ";
        for(size_t j = 0; j < row.size(); j++) {
            cout << fixed << setprecision(3) << row[j];
            if(j < row.size()-1) cout << ", ";
        }
        cout << " ]" << endl;
    }
}

// Функції для генерації
double generateRandomNumber() {
    return (rand() % 10) - 5; // випадкові числа від -5 до 4
}

vector<double> generateRandomVector(int n) {
    vector<double> v(n);
    for(int i = 0; i < n; i++) {
        v[i] = generateRandomNumber();
    }
    return v;
}

vector<vector<double>> generateRandomMatrix(int n) {
    vector<vector<double>> M(n, vector<double>(n));
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            M[i][j] = generateRandomNumber();
        }
    }
    return M;
}

// Введення вручну
vector<double> inputVector(int n, const string& name) {
    vector<double> v(n);
    cout << "Введіть елементи вектора " << name << ":" << endl;
    for(int i = 0; i < n; i++) {
        cout << name << "[" << i+1 << "] = ";
        cin >> v[i];
    }
    return v;
}

vector<vector<double>> inputMatrix(int n, const string& name) {
    vector<vector<double>> M(n, vector<double>(n));
    cout << "Введіть елементи матриці " << name << " розмірності " << n << "x" << n << ":" << endl;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cout << name << "[" << i+1 << "][" << j+1 << "] = ";
            cin >> M[i][j];
        }
    }
    return M;
}

// Спеціальні функції для задачі

// Обчислення вектора b: bi = 5 / i^3
vector<double> calculate_b(int n) {
    vector<double> b(n);
    for(int i = 0; i < n; i++) {
        int index = i + 1;
        b[i] = 5.0 / (index * index * index);
    }
    return b;
}

// Обчислення вектора Y2: Yi = sum( (Bi_j^3 - Ai_j) / (j^3 + Ai_j^2) )
vector<double> calculate_Y2(const vector<vector<double>>& B, const vector<vector<double>>& A) {
    int n = B.size();
    vector<double> Y2(n, 0.0);
    for(int i = 0; i < n; i++) {
        double sum = 0.0;
        for(int j = 0; j < n; j++) {
            double numerator = (B[i][j] * B[i][j] * B[i][j]) - A[i][j];
            double denominator = ((j+1)*(j+1)*(j+1)) + A[i][j]*A[i][j];
            sum += numerator / denominator;
        }
        Y2[i] = sum;
    }
    return Y2;
}

// Обчислення матриці C2: Cij = 1 / (i^2 + j)
vector<vector<double>> calculate_C2(int n) {
    vector<vector<double>> C2(n, vector<double>(n));
    for(int i = 0; i < n; i++) {
        int rowIndex = i + 1;
        for(int j = 0; j < n; j++) {
            int colIndex = j + 1;
            C2[i][j] = 1.0 / (rowIndex * rowIndex + colIndex);
        }
    }
    return C2;
}

// Основні операції

// Додавання/віднімання векторів
vector<double> vectorAdd(const vector<double>& a, const vector<double>& b, double coef_b = 1.0) {
    vector<double> result(a.size());
    for(size_t i = 0; i < a.size(); i++) {
        result[i] = a[i] + coef_b * b[i];
    }
    return result;
}

// Додавання/віднімання матриць
vector<vector<double>> matrixAdd(const vector<vector<double>>& A, const vector<vector<double>>& B, double coef_B = 1.0) {
    int n = A.size();
    vector<vector<double>> result(n, vector<double>(n));
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            result[i][j] = A[i][j] + coef_B * B[i][j];
        }
    }
    return result;
}

// Множення матриць
vector<vector<double>> matrixMult(const vector<vector<double>>& A, const vector<vector<double>>& B) {
    int n = A.size();
    vector<vector<double>> result(n, vector<double>(n, 0.0));
    
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            for(int k = 0; k < n; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    
    return result;
}

// Множення матриці на вектор
vector<double> matrixVectorMult(const vector<vector<double>>& M, const vector<double>& v) {
    int n = M.size();
    vector<double> result(n, 0.0);
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            result[i] += M[i][j] * v[j];
        }
    }
    return result;
}

// Множення матриці на вектор (вектор-стрічку)
vector<vector<double>> matrixRowMult(const vector<vector<double>>& A, const vector<double>& row) {
    int n = A.size();
    vector<vector<double>> result(n, vector<double>(row.size(), 0));
    for(int i = 0; i < n; i++) {
        for(size_t j = 0; j < row.size(); j++) {
            for(int k = 0; k < n; k++) {
                result[i][j] += A[i][k] * row[k];
            }
        }
    }
    return result;
}

// Множення матриці на вектор (результат - вектор-стовпець)
vector<double> matrixColumnMult(const vector<vector<double>>& M, const vector<double>& col) {
    int n = M.size();
    vector<double> result(n, 0);
    for(int i = 0; i < n; i++) {
        for(size_t j = 0; j < col.size(); j++) {
            result[i] += M[i][j] * col[j];
        }
    }
    return result;
}

// Множення числа на вектор
vector<double> scalarVectorMult(double scalar, const vector<double>& v) {
    vector<double> result(v.size());
    for(size_t i = 0; i < v.size(); i++) {
        result[i] = scalar * v[i];
    }
    return result;
}

// Транспонування вектора (отримання рядка)
vector<vector<double>> transposeVector(const vector<double>& v) {
    vector<vector<double>> result(1, vector<double>(v.size()));
    for(size_t i = 0; i < v.size(); i++) {
        result[0][i] = v[i];
    }
    return result;
}

// Скалярний добуток векторів
double dotProduct(const vector<double>& a, const vector<double>& b) {
    double result = 0.0;
    for(size_t i = 0; i < a.size(); i++) {
        result += a[i] * b[i];
    }
    return result;
}

// Функція s(x) = x / (1 + x^2)
double s(double x) {
    return x / (1 + x * x);
}

// Обчислення x з розкладу: x = ( (M1 + M2) * y3 + M3 * y2 ) + d * b
vector<double> calculateX(const vector<vector<double>>& M1, const vector<vector<double>>& M2,
                          const vector<vector<double>>& M3, const vector<double>& y3,
                          const vector<double>& y2, double d, const vector<double>& b) {
    int n = b.size();
    
    // Етап 1: M1 + M2
    vector<vector<double>> M_sum = matrixAdd(M1, M2, 1.0);
    
    // Етап 2: (M1 + M2) * y3
    vector<double> M_sum_y3 = matrixVectorMult(M_sum, y3);
    
    // Етап 3: M3 * y2
    vector<double> M3_y2 = matrixVectorMult(M3, y2);
    
    // Етап 4: d * b
    vector<double> d_b = scalarVectorMult(d, b);
    
    // Етап 5: x = (M1 + M2)*y3 + M3*y2 + d*b
    vector<double> x(n);
    for(int i = 0; i < n; i++) {
        x[i] = M_sum_y3[i] + M3_y2[i] + d_b[i];
    }
    return x;
}

// Основна програма
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
	
    srand(time(0));
    
    int n;
    int choice;
    bool showIntermediate = false;
    
    cout << "=== Лабораторна робота 4: Декомпозиція ===" << endl;
    cout << "Варіант 5" << endl << endl;
    
    // Введення розмірності
    while(true) {
        cout << "Введіть розмірність матриць (n > 0): ";
        cin >> n;
        if(n > 0) break;
        cout << "Помилка: n має бути більше за 0. Спробуйте ще раз." << endl;
    }
    
    // Вибір способу введення
    cout << "\nОберіть спосіб заповнення даних:" << endl;
    cout << "1 - випадкове заповнення" << endl;
    cout << "2 - ручне введення" << endl;
    cout << "Ваш вибір: ";
    cin >> choice;
    
    char showChoice;
    cout << "\nПоказувати проміжні результати? (y/n): ";
    cin >> showChoice;
    showIntermediate = (showChoice == 'y' || showChoice == 'Y');
    
    // Змінні для даних
    vector<double> a(n), d(n), b(n);
    vector<vector<double>> A(n, vector<double>(n));
    vector<vector<double>> B(n, vector<double>(n));
    
    // Дані для доп. задачі
    vector<vector<double>> A1(n, vector<double>(n));
    vector<vector<double>> A2(n, vector<double>(n));
    vector<vector<double>> B2(n, vector<double>(n));
    vector<double> b1(n), c1(n);
    
    if(choice == 1) {
        // Генерація випадкових даних (додатні числа від 1 до 10)
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                A[i][j] = (rand() % 10) + 1;
                A1[i][j] = (rand() % 10) + 1;
                A2[i][j] = (rand() % 10) + 1;
                B2[i][j] = (rand() % 10) + 1;
            }
            b1[i] = (rand() % 10) + 1;
            c1[i] = (rand() % 10) + 1;
        }
        a = calculate_b(n);
        d = calculate_b(n);
        b = calculate_b(n);
        
        B = generateRandomMatrix(n);
        
        if(showIntermediate) {
            printVector(a, "Вектор a");
            printVector(d, "Вектор d");
            printVector(b, "Вектор b");
            printMatrix(A, "Матриця A");
            printMatrix(B, "Матриця B");
            printMatrix(A1, "Матриця A1");
            printMatrix(A2, "Матриця A2");
            printMatrix(B2, "Матриця B2");
            printVector(b1, "Вектор b1");
            printVector(c1, "Вектор c1");
            cout << endl;
        }
        
    } else {
        // Ручне введення
        cout << "\nВведення даних вручну:" << endl;
        
        a = inputVector(n, "a");
        d = inputVector(n, "d");
        b = inputVector(n, "b");
        
        A = inputMatrix(n, "A");
        B = inputMatrix(n, "B");
        
        cout << "\nВведіть матрицю A1:" << endl;
        A1 = inputMatrix(n, "A1");
        
        cout << "\nВведіть матрицю A2:" << endl;
        A2 = inputMatrix(n, "A2");
        
        cout << "\nВведіть матрицю B2:" << endl;
        B2 = inputMatrix(n, "B2");
        
        cout << "\nВведіть елементи вектора b1:" << endl;
        for(int i = 0; i < n; i++) {
            cout << "b1[" << i+1 << "] = ";
            cin >> b1[i];
        }
        
        cout << "\nВведіть елементи вектора c1:" << endl;
        for(int i = 0; i < n; i++) {
            cout << "c1[" << i+1 << "] = ";
            cin >> c1[i];
        }
    }
    
    cout << "\n=== Початок обчислень ===" << endl << endl;
    
    // Рівень 1: Паралельні обчислення
    cout << "Етап 1: Обчислення базових елементів" << endl;
    
    vector<double> b_calc = calculate_b(n);
    vector<vector<double>> C2 = calculate_C2(n);
    
    if(showIntermediate) {
        printVector(b_calc, "Вектор b (bi = 5/i^3)");
        printMatrix(C2, "Матриця C2 (Cij = 1/(i^2+j))");
        cout << endl;
    }
    
    // Рівень 2: Обчислення y1, y2, Y3
    cout << "Етап 2: Обчислення y1, y2, Y3" << endl;
    
    vector<double> y1 = matrixVectorMult(A, b_calc);
    
    vector<double> diff_b1_c1 = vectorAdd(scalarVectorMult(5, b1), c1, -1.0);
    vector<double> y2 = matrixVectorMult(A1, diff_b1_c1);
    
    vector<double> Y3 = calculate_Y2(B2, A2);
    
    if(showIntermediate) {
        printVector(y1, "Вектор y1 (A * b)");
        printVector(y2, "Вектор y2 (A1 * (5b1 - c1))");
        printVector(Y3, "Вектор Y3 (Y2i)");
        cout << endl;
    }
    
    // Рівень 3: Обчислення d1, d2
    cout << "Етап 3: Обчислення d1, d2" << endl;
    
    double d1 = dotProduct(a, y1);
    double d2 = dotProduct(b, Y3);
    
    double d_result = d1 + d2;
    
    if(showIntermediate) {
        cout << "Скаляр d1 = a * y1 = " << fixed << setprecision(3) << d1 << endl;
        cout << "Скаляр d2 = b * Y3 = " << fixed << setprecision(3) << d2 << endl;
        cout << "Скаляр d = d1 + d2 = " << fixed << setprecision(3) << d_result << endl;
        cout << endl;
    }
    
    // Рівень 4: Формування матриць M1, M2, M3
    cout << "Етап 4: Формування матриць M1, M2, M3" << endl;
    
    // M1 = A * B
    vector<vector<double>> M1 = matrixMult(A, B);
    
    // M2 = C2 * A
    vector<vector<double>> M2 = matrixMult(C2, A);
    
    // M3 = A1 * B2
    vector<vector<double>> M3 = matrixMult(A1, B2);
    
    if(showIntermediate) {
        printMatrix(M1, "Матриця M1 = A * B");
        printMatrix(M2, "Матриця M2 = C2 * A");
        printMatrix(M3, "Матриця M3 = A1 * B2");
        cout << endl;
    }
    
    // Рівень 5: Обчислення y3
    cout << "Етап 5: Обчислення y3" << endl;
    
    vector<double> y3(n);
    for(int i = 0; i < n; i++) {
        y3[i] = s(y1[i] + Y3[i]);
    }
    
    if(showIntermediate) {
        printVector(y3, "Вектор y3 = s(y1 + Y3)");
        cout << endl;
    }
    
    // Рівень 6: Обчислення x
    cout << "Етап 6: Обчислення вектора x" << endl;
    
    vector<double> x = calculateX(M1, M2, M3, y3, y2, d_result, b);
    
    if(showIntermediate) {
        printVector(x, "Проміжний x");
        cout << endl;
    }
    
    // Корекція x (нормалізація)
    double max_val = 0.0;
    for(int i = 0; i < n; i++) {
        if(abs(x[i]) > max_val) max_val = abs(x[i]);
    }
    if(max_val > 1e6) {
        for(int i = 0; i < n; i++) {
            x[i] /= max_val;
        }
        cout << "\nЗауваження: Результат нормалізовано (поділено на " << max_val << ")" << endl;
    }
    
    cout << "\n=== ФІНАЛЬНИЙ РЕЗУЛЬТАТ ===" << endl;
    printVector(x, "x");
    
    cout << "\n=== Аналіз паралелізму ===" << endl;
    cout << "Рівень паралелізму: середньоблоковий (рівень підзадач)" << endl;
    cout << "Залежності:" << endl;
    cout << "- Залежність за даними: між різними рівнями декомпозиції" << endl;
    cout << "- Залежність за керуванням: послідовність обчислень визначена заздалегідь" << endl;
    cout << "- В межах одного рівня: відсутня залежність даних" << endl;
    cout << "Обмін даними: через спільні змінні" << endl;

    cout << "\n\nНатисніть Enter для завершення програми...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    
    return 0;
}
