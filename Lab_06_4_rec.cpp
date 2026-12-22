// Lab_06_4_rec.cpp
// Сембратович Богдан Мирославович
// Лабораторна робота № 6.4 (рекурсивний спосіб)
// Опрацювання та впорядкування одновимірних динамічних масивів
// Варіант 16

#include <iostream>
#include <iomanip>
#include <ctime>
#include <cmath>
using namespace std;

void Create(double* a, const int n, int i);
void Print(double* a, const int n, int i);
int CountNegative(double* a, const int n, int i);
int FindMinAbsIdx(double* a, const int n, int i, int minIdx);
double SumAbsFrom(double* a, const int n, int i);
void ReplaceNeg(double* a, const int n, int i);
void SortAsc(double* a, int left, int right);

int main()
{
    srand((unsigned)time(NULL));
    int n;
    cout << "n = "; cin >> n;

    double* a = new double[n];
    Create(a, n, 0);
    cout << "Масив: ";
    Print(a, n, 0);

    cout << "Кількість від'ємних = " << CountNegative(a, n, 0) << endl;

    int minIdx = FindMinAbsIdx(a, n, 1, 0);
    cout << "Сума модулів після мін. за модулем = "
         << SumAbsFrom(a, n, minIdx + 1) << endl;

    ReplaceNeg(a, n, 0);
    SortAsc(a, 0, n - 1);
    cout << "Після заміни і сортування: ";
    Print(a, n, 0);

    delete[] a;
    return 0;
}

void Create(double* a, const int n, int i)
{
    a[i] = -20.0 + (double)rand() / RAND_MAX * 40.0;
    if (i < n - 1) Create(a, n, i + 1);
}

void Print(double* a, const int n, int i)
{
    cout << setw(8) << setprecision(3) << a[i];
    if (i < n - 1) Print(a, n, i + 1);
    else cout << endl;
}

int CountNegative(double* a, const int n, int i)
{
    if (i >= n) return 0;
    return (a[i] < 0 ? 1 : 0) + CountNegative(a, n, i + 1);
}

int FindMinAbsIdx(double* a, const int n, int i, int minIdx)
{
    if (i >= n) return minIdx;
    if (fabs(a[i]) < fabs(a[minIdx])) minIdx = i;
    return FindMinAbsIdx(a, n, i + 1, minIdx);
}

double SumAbsFrom(double* a, const int n, int i)
{
    if (i >= n) return 0;
    return fabs(a[i]) + SumAbsFrom(a, n, i + 1);
}

void ReplaceNeg(double* a, const int n, int i)
{
    if (i >= n) return;
    if (a[i] < 0) a[i] = a[i] * a[i];
    ReplaceNeg(a, n, i + 1);
}

void SortAsc(double* a, int left, int right)
{
    // рекурсивне сортування вставками
    if (left >= right) return;
    SortAsc(a, left, right - 1);
    double key = a[right];
    int j = right - 1;
    while (j >= left && a[j] > key)
    {
        a[j + 1] = a[j];
        j--;
    }
    a[j + 1] = key;
}
