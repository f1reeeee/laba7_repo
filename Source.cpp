#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

void readPoints(double**& points, int& count);
void readLines(double**& lines, int& count);
void findBestPairs(double** points, int pCount, double** lines, int lCount, int*& bestPairs, int& pairCount, int& maxCount);
bool isParallel(double A1, double B1, double C1, double A2, double B2, double C2);
void writeResults(double** points, int* bestPairs, int pairCount, int maxCount, double** lines, int lCount);
double** createArray(int rows, int cols);
void deleteArray(double** arr, int rows);

int main() {
	setlocale(LC_ALL, "ru_RU.UTF-8");
    cout << "Автор: Болбас Ярослав Витальевич\n";
    cout << "Группа: 5354\n";
    cout << "Версия: 7.0\n\n";

    double** points = nullptr;
    double** lines = nullptr;
    int pCount = 0, lCount = 0;

    ofstream proto("protocol.txt");
    proto << "ПРОТОКОЛ РАБОТЫ ПРОГРАММЫ\n";
    proto << "=========================\n\n";
    proto.close();

    readPoints(points, pCount);
    readLines(lines, lCount);

    if (pCount < 2) {
        cout << "Ошибка: нужно минимум 2 точки!\n";
        if (points) deleteArray(points, pCount);
        return 1;
    }

    if (lCount == 0) {
        cout << "Ошибка: нет прямых!\n";
        if (points) deleteArray(points, pCount);
        return 1;
    }

    cout << "Точек: " << pCount << endl;
    cout << "Прямых: " << lCount << endl;

    proto.open("protocol.txt", ios::app);
    proto << "МНОЖЕСТВО ТОЧЕК A (" << pCount << " точек):\n";
    for (int i = 0; i < pCount; i++) {
        proto << i + 1 << ". (" << points[i][0] << "; " << points[i][1] << ")\n";
    }
    proto << endl;

    proto << "МНОЖЕСТВО ПРЯМЫХ B (" << lCount << " прямых):\n";
    for (int i = 0; i < lCount; i++) {
        proto << i + 1 << ". " << lines[i][0] << "x + " << lines[i][1] << "y + " << lines[i][2] << " = 0\n";
    }
    proto << endl;
    proto.close();

    int* bestPairs = nullptr;
    int pairCount = 0, maxCount = 0;
    findBestPairs(points, pCount, lines, lCount, bestPairs, pairCount, maxCount);

    if (pairCount > 0) {
        writeResults(points, bestPairs, pairCount, maxCount, lines, lCount);
        cout << "Найдено " << pairCount << " пар точек, параллельных " << maxCount << " прямым\n";
    }
    else {
        cout << "Ничего не найдено!\n";
    }

    if (points) deleteArray(points, pCount);
    if (lines) deleteArray(lines, lCount);
    if (bestPairs) delete[] bestPairs;

    return 0;
}

double** createArray(int rows, int cols) {
    double** arr = new double* [rows];
    for (int i = 0; i < rows; i++) {
        arr[i] = new double[cols];
    }
    return arr;
}

void deleteArray(double** arr, int rows) {
    for (int i = 0; i < rows; i++) {
        delete[] arr[i];
    }
    delete[] arr;
}


void readPoints(double**& points, int& count) {
    fstream f("points.txt", ios::in);
    if (!f.is_open()) {
        cout << "Ошибка открытия points.txt!\n";
        return;
    }

    count = 0;
    double tempX[1000], tempY[1000];
    int skippedPoints = 0;
    int skippedDuplicates = 0;

    ofstream proto("protocol.txt", ios::app);
    proto << "ЧТЕНИЕ ТОЧЕК ИЗ ФАЙЛА:\n";
    proto << "======================\n";

    while (!f.eof() && count < 1000) {
        double numbers[2];
        int numbersFound = 0;
        char c;

        while (f.get(c)) {
            if (c == '\n') {
                break;
            }

            if ((c >= '0' && c <= '9') || c == '.' || c == '-' || c == '+') {
                f.unget();
                double num;
                f >> num;

                if (!f.fail() && numbersFound < 2) {
                    numbers[numbersFound++] = num;
                }
                else {
                    f.clear(); 
                }
            }
        }

        if (numbersFound == 2) {
            double x = numbers[0];
            double y = numbers[1];

            // Проверка на дубликаты
            bool isDuplicate = false;
            for (int i = 0; i < count; i++) {
                if (fabs(tempX[i] - x) < 1e-4 && fabs(tempY[i] - y) < 1e-4) {
                    isDuplicate = true;
                    skippedDuplicates++;
                    proto << "ОТКИНУТА одинаковая точка: (" << x << ", " << y << ") - дубликат точки " << i + 1 << "\n";
                    break;
                }
            }

            if (!isDuplicate) {
                tempX[count] = x;
                tempY[count] = y;
                count++;
                proto << "Прочитана точка: (" << x << ", " << y << ")\n";
            }
        }
        else if (numbersFound > 0) {
            skippedPoints++;
            proto << "Пропущена строка: найдено " << numbersFound << " чисел (требуется 2)\n";
        }
    }

    f.close();

    proto << "Прочитано уникальных точек: " << count << "\n";
    proto << "Пропущено некорректных строк: " << skippedPoints << "\n";
    proto << "Откинуто одинаковых точек: " << skippedDuplicates << "\n\n";
    proto.close();

    if (count > 0) {
        points = createArray(count, 2);
        for (int i = 0; i < count; i++) {
            points[i][0] = tempX[i];
            points[i][1] = tempY[i];
        }
    }
}

void readLines(double**& lines, int& count) {
    fstream f("lines.txt", ios::in);
    if (!f.is_open()) {
        cout << "Ошибка открытия lines.txt!\n";
        return;
    }

    count = 0;
    double tempA[1000], tempB[1000], tempC[1000];
    int skippedLines = 0;

    ofstream proto("protocol.txt", ios::app);
    proto << "ЧТЕНИЕ ПРЯМЫХ ИЗ ФАЙЛА:\n";
    proto << "=======================\n";

    while (!f.eof() && count < 1000) {
        double numbers[3];
        int numbersFound = 0;
        char c;

        while (f.get(c)) {
            if (c == '\n') {
                break;
            }

            if ((c >= '0' && c <= '9') || c == '.' || c == '-' || c == '+') {
                f.unget();
                double num;
                f >> num;

                if (!f.fail() && numbersFound < 3) {
                    numbers[numbersFound++] = num;
                }
                else {
                    f.clear();
                }
            }
        }

        if (numbersFound == 3) {
            double a = numbers[0];
            double b = numbers[1];
            double c = numbers[2];

            // Проверка на вырожденность прямой
            if (fabs(a) < 1e-4 && fabs(b) < 1e-4) {
                proto << "ОТКИНУТА вырожденная прямая: " << a << " " << b << " " << c << " (A=B=0)\n";
                skippedLines++;
            }
            else {
                tempA[count] = a;
                tempB[count] = b;
                tempC[count] = c;
                count++;
                proto << "Прочитана прямая: " << a << " " << b << " " << c << "\n";
            }
        }
        else if (numbersFound > 0) {
            skippedLines++;
            proto << "Пропущена строка: найдено " << numbersFound << " чисел (требуется 3)\n";
        }
    }

    f.close();

    proto << "Прочитано прямых: " << count << "\n";
    proto << "Откинуто некорректных строк: " << skippedLines << "\n\n";
    proto.close();

    if (count > 0) {
        lines = createArray(count, 3);
        for (int i = 0; i < count; i++) {
            lines[i][0] = tempA[i];
            lines[i][1] = tempB[i];
            lines[i][2] = tempC[i];
        }
    }
}


void findBestPairs(double** points, int pCount, double** lines, int lCount, int*& bestPairs, int& pairCount, int& maxCount) {
    maxCount = 0;
    pairCount = 0;

    int tempPairs[2000][2]; 
    int tempCounts[2000];  
    int totalPairs = 0;

    ofstream proto("protocol.txt", ios::app);
    proto << "ПОИСК ОПТИМАЛЬНЫХ ПАР:\n";
    proto << "=====================\n";

    for (int i = 0; i < pCount; i++) {
        for (int j = i + 1; j < pCount; j++) {
            if (fabs(points[i][0] - points[j][0]) < 1e-4 &&
                fabs(points[i][1] - points[j][1]) < 1e-4) {
                proto << "ОТКИНУТЫ одинаковые точки: " << i + 1 << "(" << points[i][0] << "," << points[i][1]
                    << ") и " << j + 1 << "(" << points[j][0] << "," << points[j][1] << ")\n";
                continue;
            }

            double A_line = points[j][1] - points[i][1];
            double B_line = points[i][0] - points[j][0];
            double C_line = points[j][0] * points[i][1] - points[i][0] * points[j][1];

            proto << "Прямая через точки " << i + 1 << " и " << j + 1 << ": ";
            proto << A_line << "x + " << B_line << "y + " << C_line << " = 0\n";

            int count = 0;

            proto << "Параллельные прямые из множества B:\n";
            for (int k = 0; k < lCount; k++) {
                if (isParallel(A_line, B_line, C_line, lines[k][0], lines[k][1], lines[k][2])) {
                    count++;
                    proto << "  - " << lines[k][0] << "x + " << lines[k][1] << "y + " << lines[k][2] << " = 0\n";
                }
            }

            proto << "Точки " << i + 1 << "(" << points[i][0] << "," << points[i][1] << ") и "
                << j + 1 << "(" << points[j][0] << "," << points[j][1] << "): параллельно "
                << count << " прямым из множества B\n";

            // Сохранение пары и ее счетчика
            tempPairs[totalPairs][0] = i;
            tempPairs[totalPairs][1] = j;
            tempCounts[totalPairs] = count;
            totalPairs++;

            if (count > maxCount) {
                maxCount = count;
                proto << "--> НОВЫЙ МАКСИМУМ!\n";
            }
            proto << "---\n";
        }
    }

    //все пары с максимальным счетчиком
    int bestCount = 0;
    for (int i = 0; i < totalPairs; i++) {
        if (tempCounts[i] == maxCount) {
            bestCount++;
        }
    }

    if (bestCount > 0) {
        bestPairs = new int[bestCount * 2]; 
        pairCount = bestCount;

        int index = 0;
        for (int i = 0; i < totalPairs; i++) {
            if (tempCounts[i] == maxCount) {
                bestPairs[index * 2] = tempPairs[i][0];     // точка1
                bestPairs[index * 2 + 1] = tempPairs[i][1]; // точка2
                index++;
            }
        }
    }

    proto << "\nИТОГ: найдено " << pairCount << " пар точек, параллельных " << maxCount << " прямым\n";
    proto.close();
}

bool isParallel(double A1, double B1, double C1, double A2, double B2, double C2) {
    double det = A1 * B2 - A2 * B1;
    return fabs(det) < 1e-4;
}

void writeResults(double** points, int* bestPairs, int pairCount, int maxCount, double** lines, int lCount) {
    ofstream f("result.txt");
    ofstream proto("protocol.txt", ios::app);

    f << "РЕЗУЛЬТАТ ПОИСКА\n";
    f << "================\n\n";
    f << "Найдено " << pairCount << " пар точек, параллельных " << maxCount << " прямым:\n\n";

    proto << "\nРЕЗУЛЬТАТЫ ПОИСКА:\n";
    proto << "================\n";
    proto << "Найдено " << pairCount << " пар точек, параллельных " << maxCount << " прямым:\n\n";

    for (int p = 0; p < pairCount; p++) {
        int i = bestPairs[p * 2];
        int j = bestPairs[p * 2 + 1];

        f << "Пара " << p + 1 << ":\n";
        f << "Точка 1: (" << points[i][0] << ", " << points[i][1] << ")\n";
        f << "Точка 2: (" << points[j][0] << ", " << points[j][1] << ")\n";

        double A = points[j][1] - points[i][1];
        double B = points[i][0] - points[j][0];
        double C = points[j][0] * points[i][1] - points[i][0] * points[j][1];
        f << "Уравнение прямой: " << A << "x + " << B << "y + " << C << " = 0\n";

        f << "Параллельные прямые:\n";
        proto << "Пара " << p + 1 << ": точки " << i + 1 << " и " << j + 1 << "\n";
        proto << "Параллельные прямые:\n";

        int found = 0;
        for (int k = 0; k < lCount; k++) {
            if (isParallel(A, B, C, lines[k][0], lines[k][1], lines[k][2])) {
                found++;
                f << "  " << found << ". " << lines[k][0] << "x + " << lines[k][1] << "y + " << lines[k][2] << " = 0\n";
                proto << "  " << found << ". " << lines[k][0] << "x + " << lines[k][1] << "y + " << lines[k][2] << " = 0\n";
            }
        }
        f << "\n";
        proto << "\n";
    }

    f.close();
    proto.close();
}