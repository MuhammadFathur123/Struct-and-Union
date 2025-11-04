#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int CLASS_SIZE = 20;

struct studentType {
    string studentFName;
    string studentLName;
    int    testScore;   // 0..100
    char   grade;       // A..F
};

// a) baca data
void readData(ifstream& in, studentType a[], int n) {
    for (int i = 0; i < n; ++i) {
        in >> a[i].studentFName >> a[i].studentLName >> a[i].testScore;
    }
}

// b) beri grade dari skor
void assignGrades(studentType a[], int n) {
    for (int i = 0; i < n; ++i) {
        int s = a[i].testScore;
        if      (s >= 90) a[i].grade = 'A';
        else if (s >= 80) a[i].grade = 'B';
        else if (s >= 70) a[i].grade = 'C';
        else if (s >= 60) a[i].grade = 'D';
        else              a[i].grade = 'F';
    }
}

// c) cari skor tertinggi
int findHighestScore(const studentType a[], int n) {
    int mx = a[0].testScore;
    for (int i = 1; i < n; ++i) mx = max(mx, a[i].testScore);
    return mx;
}

// d) cetak nama-nama dengan skor tertinggi (bisa ke layar ATAU file)
void printTopScorers(ostream& out, const studentType a[], int n, int high) {
    out << "\nHighest test score: " << high << '\n';
    out << "Student(s) with the highest score:\n";
    for (int i = 0; i < n; ++i) {
        if (a[i].testScore == high) {
            out << a[i].studentLName << ", " << a[i].studentFName << '\n';
        }
    }
}

// util: cetak laporan utama (bisa ke layar ATAU file)
void printReport(ostream& out, const studentType a[], int n) {
    out << left;
    out << setw(28) << "Name (Last, First)"
        << setw(8)  << "Score"
        << "Grade\n";
    out << string(28+8+6, '-') << '\n';

    for (int i = 0; i < n; ++i) {
        string name = a[i].studentLName + ", " + a[i].studentFName;
        out << setw(28) << name
            << setw(8)  << a[i].testScore
            << a[i].grade << '\n';
    }
}

int main() {
    ifstream in("students.txt");   // berkas input
    ofstream out("report.txt");    // berkas output

    if (!in) { cerr << "Tidak bisa membuka students.txt\n"; return 1; }
    if (!out){ cerr << "Tidak bisa membuka report.txt\n";   return 1; }

    studentType cls[CLASS_SIZE];

    readData(in, cls, CLASS_SIZE);
    assignGrades(cls, CLASS_SIZE);

    // --- Cetak ke layar ---
    printReport(cout, cls, CLASS_SIZE);
    int high = findHighestScore(cls, CLASS_SIZE);
    printTopScorers(cout, cls, CLASS_SIZE, high);

    cout << "\n(Report juga disimpan ke file: report.txt)\n";

    // --- Cetak ke file ---
    printReport(out, cls, CLASS_SIZE);
    printTopScorers(out, cls, CLASS_SIZE, high);

    return 0;
}
