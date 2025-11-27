#include "lab10_2.h"
#include <windows.h> 

int main() {

    int N;
    cout << "Count of students: "; cin >> N;
    Student* p = new Student[N];

    Create(p, N);

    cout << "\n[1] Index Sort Result:" << endl;
    int* I = SortIndex(p, N);
    PrintIndexSorted(p, I, N);
    delete[] I;

    cout << "\n[2] Physical Sort:" << endl;
    SortPhysical(p, N);
    cout << "Array is physically sorted!" << endl;
    Print(p, N);

    cout << "\n[3] Binary Search:" << endl;
    string sname; int spec_code, math;
    cout << "Surname: "; cin >> sname;
    cout << "Specialty (0-4): "; cin >> spec_code;
    cout << "Math Grade: "; cin >> math;

    int idx = BinSearch(p, N, sname, (Specialty)spec_code, math);

    if (idx != -1)
        cout << "Found student at sorted position: " << idx + 1 << endl;
    else
        cout << "Student not found." << endl;

    delete[] p;
    return 0;
}