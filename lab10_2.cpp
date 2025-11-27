#include "lab10_2.h"
#include <iomanip>
#include <algorithm>

string GetSpecialtyStr(Specialty s) {
    switch (s) {
    case KN: return "KN";
    case INF: return "Informatics";
    case MATH_ECON: return "Math & Econ";
    case PHYS_INF: return "Phys & Inf";
    case TRUD_NAVCH: return "Labor Train.";
    default: return "Unknown";
    }
}

void Create(Student* p, const int N) {
    int spec_input;
    for (int i = 0; i < N; i++) {
        cout << "Student #" << i + 1 << endl;
        cin.get();
        cout << "Surname: "; getline(cin, p[i].surname);
        cout << "Course: "; cin >> p[i].course;
        cout << "Specialty (0-KN, 1-INF, 2-MathEcon, 3-PhysInf, 4-Trud): ";
        cin >> spec_input;
        p[i].specialty = (Specialty)spec_input;
        cout << "Physics: "; cin >> p[i].physics;
        cout << "Math: "; cin >> p[i].math;

        switch (p[i].specialty) {
        case KN: cout << "Programming: "; cin >> p[i].programming; break;
        case INF: cout << "Num. Methods: "; cin >> p[i].num_methods; break;
        default: cout << "Pedagogy: "; cin >> p[i].pedagogy; break;
        }
        cout << endl;
    }
}

void Print(Student* p, const int N) {
    cout << "=================================================================" << endl;
    cout << "| No | Surname        | Spec         | Math | Phys | Profile    |" << endl;
    cout << "-----------------------------------------------------------------" << endl;
    for (int i = 0; i < N; i++) {
        cout << "| " << setw(2) << i + 1 << " | "
            << setw(14) << left << p[i].surname << " | "
            << setw(12) << GetSpecialtyStr(p[i].specialty) << " | "
            << setw(4) << right << p[i].math << " | "
            << setw(4) << p[i].physics << " | ";

        int profile = 0;
        switch (p[i].specialty) {
        case KN: profile = p[i].programming; break;
        case INF: profile = p[i].num_methods; break;
        default: profile = p[i].pedagogy; break;
        }
        cout << setw(10) << profile << " |" << endl;
    }
    cout << "=================================================================" << endl;
}

bool Compare(const Student& a, const Student& b) {
    if (a.specialty != b.specialty)
        return a.specialty < b.specialty;
    if (a.math != b.math)
        return a.math < b.math;
    return a.surname < b.surname;
}

void SortPhysical(Student* p, const int N) {
    sort(p, p + N, Compare);
}

int* SortIndex(Student* p, const int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++) I[i] = i;

    for (int i = 1; i < N; i++) {
        int value = I[i];
        int j = i - 1;
        while (j >= 0 && Compare(p[value], p[I[j]])) {
            I[j + 1] = I[j];
            j--;
        }
        I[j + 1] = value;
    }
    return I;
}

void PrintIndexSorted(Student* p, int* I, const int N) {
    cout << "\n--- INDEX SORTED VIEW ---" << endl;
    cout << "Surname        | Spec         | Math" << endl;
    for (int k = 0; k < N; k++) {
        int i = I[k];
        cout << setw(14) << left << p[i].surname << " | "
            << setw(12) << GetSpecialtyStr(p[i].specialty) << " | "
            << p[i].math << endl;
    }
}

int BinSearch(Student* p, const int N, const string& surname, Specialty spec, int math) {
    int L = 0, R = N - 1, m;
    while (L <= R) {
        m = (L + R) / 2;
        if (p[m].specialty == spec && p[m].math == math && p[m].surname == surname)
            return m;

        bool less = false;
        if (p[m].specialty < spec) less = true;
        else if (p[m].specialty == spec && p[m].math < math) less = true;
        else if (p[m].specialty == spec && p[m].math == math && p[m].surname < surname) less = true;

        if (less) L = m + 1;
        else R = m - 1;
    }
    return -1;
}