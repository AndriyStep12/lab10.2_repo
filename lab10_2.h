#pragma once
#include <string>
#include <iostream>
using namespace std;

enum Specialty { KN, INF, MATH_ECON, PHYS_INF, TRUD_NAVCH };

struct Student {
    string surname;
    unsigned course;
    Specialty specialty;
    int physics;
    int math;
    union {
        int programming;
        int num_methods;
        int pedagogy;
    };
};

void Create(Student* p, const int N);
void Print(Student* p, const int N);
string GetSpecialtyStr(Specialty s);
void SortPhysical(Student* p, const int N);
int* SortIndex(Student* p, const int N);
void PrintIndexSorted(Student* p, int* I, const int N);
int BinSearch(Student* p, const int N, const string& surname, Specialty spec, int math);