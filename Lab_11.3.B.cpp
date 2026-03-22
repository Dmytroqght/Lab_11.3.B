// Lab_11.3.B.cpp 

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

struct StudentB {
    int id;
    char surname[50];
    int course;
    int specialty;
    int gradePhysics;
    int gradeMath;
    int gradeProgramming;
    int gradeNumMethods;
    int gradePedagogy;
};

struct IndexRecordB {
    int physics;
    int specialty;
    char surname[50];
    int pos;
};

void GetValidInt(int& val) {
    while (!(cin >> val)) {
        cin.clear();
        while (cin.get() != '\n') continue;
        cout << "Помилка! Введіть ціле число: ";
    }
}

void AppendToFileB(const char* filename) {
    ofstream fout(filename, ios::binary | ios::app);
    if (!fout) { cerr << "Помилка відкриття файлу!\n"; return; }

    StudentB st = { 0 };
    cout << "Введіть номер у групі: "; GetValidInt(st.id);
    cout << "Введіть прізвище: "; cin >> st.surname;
    cout << "Введіть курс: "; GetValidInt(st.course);
    cout << "Спеціальність (1-Програм., 2-Чис.мет., 3-Педагог.): "; GetValidInt(st.specialty);
    cout << "Оцінка з фізики: "; GetValidInt(st.gradePhysics);
    cout << "Оцінка з математики: "; GetValidInt(st.gradeMath);

    if (st.specialty == 1) { cout << "Оцінка з програмування: "; GetValidInt(st.gradeProgramming); }
    else if (st.specialty == 2) { cout << "Оцінка з чис. методів: "; GetValidInt(st.gradeNumMethods); }
    else if (st.specialty == 3) { cout << "Оцінка з педагогіки: "; GetValidInt(st.gradePedagogy); }

    fout.write((char*)&st, sizeof(StudentB));
    cout << "Запис додано.\n";
}

void PrintFileB(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) { cerr << "Помилка відкриття файлу!\n"; return; }

    int width = 84;
    cout << "\n" << string(width, '=') << "\n";
    cout << "| " << left << setw(3) << "№" << " | " << left << setw(15) << "Прізвище"
        << " | " << right << setw(4) << "Курс" << " | " << right << setw(5) << "Спец."
        << " | " << right << setw(4) << "Фіз." << " | " << right << setw(4) << "Мат."
        << " | " << right << setw(8) << "Програм." << " | " << right << setw(8) << "Чис.мет."
        << " | " << right << setw(8) << "Педагог." << " |\n";
    cout << string(width, '-') << "\n";

    StudentB st;
    while (fin.read((char*)&st, sizeof(StudentB))) {
        cout << "| " << left << setw(3) << st.id << " | " << left << setw(15) << st.surname
            << " | " << right << setw(4) << st.course << " | " << right << setw(5) << st.specialty
            << " | " << right << setw(4) << st.gradePhysics << " | " << right << setw(4) << st.gradeMath
            << " | " << right << setw(8) << (st.specialty == 1 ? to_string(st.gradeProgramming) : "-")
            << " | " << right << setw(8) << (st.specialty == 2 ? to_string(st.gradeNumMethods) : "-")
            << " | " << right << setw(8) << (st.specialty == 3 ? to_string(st.gradePedagogy) : "-") << " |\n";
    }
    cout << string(width, '=') << "\n\n";
}

bool IsGreaterB(const StudentB& s1, const StudentB& s2) {
    if (s1.gradePhysics > s2.gradePhysics) return true;
    if (s1.gradePhysics == s2.gradePhysics) {
        if (s1.specialty > s2.specialty) return true;
        if (s1.specialty == s2.specialty) {
            if (strcmp(s1.surname, s2.surname) > 0) return true;
        }
    }
    return false;
}

void PhysicalSortB(const char* filename) {
    fstream f(filename, ios::binary | ios::in | ios::out);
    if (!f) return;

    f.seekg(0, ios::end);
    int count = f.tellg() / sizeof(StudentB);

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            StudentB s1, s2;
            f.seekg(j * sizeof(StudentB));
            f.read((char*)&s1, sizeof(StudentB));
            f.read((char*)&s2, sizeof(StudentB));

            if (IsGreaterB(s1, s2)) {
                f.seekp(j * sizeof(StudentB));
                f.write((char*)&s2, sizeof(StudentB));
                f.write((char*)&s1, sizeof(StudentB));
            }
        }
    }
}

void CreateSortedIndexB(const char* dataFilename, const char* idxFilename) {
    ifstream f(dataFilename, ios::binary);
    ofstream idx(idxFilename, ios::binary);
    if (!f || !idx) return;

    StudentB st;
    int pos = 0;
    while (f.read((char*)&st, sizeof(StudentB))) {
        IndexRecordB ir;
        ir.physics = st.gradePhysics;
        ir.specialty = st.specialty;
        strcpy(ir.surname, st.surname);
        ir.pos = pos++;
        idx.write((char*)&ir, sizeof(IndexRecordB));
    }
    f.close(); idx.close();

    fstream fidx(idxFilename, ios::binary | ios::in | ios::out);
    fidx.seekg(0, ios::end);
    int count = fidx.tellg() / sizeof(IndexRecordB);

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            IndexRecordB ir1, ir2;
            fidx.seekg(j * sizeof(IndexRecordB));
            fidx.read((char*)&ir1, sizeof(IndexRecordB));
            fidx.read((char*)&ir2, sizeof(IndexRecordB));

            bool swapNeeded = false;
            if (ir1.physics > ir2.physics) swapNeeded = true;
            else if (ir1.physics == ir2.physics) {
                if (ir1.specialty > ir2.specialty) swapNeeded = true;
                else if (ir1.specialty == ir2.specialty) {
                    if (strcmp(ir1.surname, ir2.surname) > 0) swapNeeded = true;
                }
            }

            if (swapNeeded) {
                fidx.seekp(j * sizeof(IndexRecordB));
                fidx.write((char*)&ir2, sizeof(IndexRecordB));
                fidx.write((char*)&ir1, sizeof(IndexRecordB));
            }
        }
    }
}

void PrintIndexFileB(const char* idxFilename) {
    ifstream fin(idxFilename, ios::binary);
    if (!fin) return;
    cout << "\nІндексний файл (Фізика -> Спец. -> Прізвище -> Позиція у файлі):\n";
    IndexRecordB ir;
    while (fin.read((char*)&ir, sizeof(IndexRecordB))) {
        cout << ir.physics << " | " << ir.specialty << " | " << ir.surname << " | pos: " << ir.pos << "\n";
    }
}

bool BinarySearchB(const char* idxFilename, int targetPhys, int targetSpec, const char* targetSurname, int& foundPos) {
    ifstream fin(idxFilename, ios::binary);
    if (!fin) return false;

    fin.seekg(0, ios::end);
    int count = fin.tellg() / sizeof(IndexRecordB);
    int left = 0, right = count - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        IndexRecordB ir;
        fin.seekg(mid * sizeof(IndexRecordB));
        fin.read((char*)&ir, sizeof(IndexRecordB));

        if (ir.physics == targetPhys && ir.specialty == targetSpec && strcmp(ir.surname, targetSurname) == 0) {
            foundPos = ir.pos;
            return true;
        }

        bool goRight = false;
        if (ir.physics < targetPhys) goRight = true;
        else if (ir.physics == targetPhys) {
            if (ir.specialty < targetSpec) goRight = true;
            else if (ir.specialty == targetSpec) {
                if (strcmp(ir.surname, targetSurname) < 0) goRight = true;
            }
        }

        if (goRight) left = mid + 1;
        else right = mid - 1;
    }
    return false;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char filename[100];
    char idxFilename[100] = "indexB.bin";
    cout << "Введіть ім'я файлу (наприклад, dataB.bin): ";
    cin >> filename;

    ofstream checkFile(filename, ios::app); checkFile.close();

    int choice;
    do {
        cout << "\n--- МЕНЮ (Рівень В) ---\n";
        cout << "1. Додати студента\n";
        cout << "2. Вивести таблицю на екран\n";
        cout << "3. Фізично відсортувати файл\n";
        cout << "4. Створити та вивести індексний файл\n";
        cout << "5. Бінарний пошук студента\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: "; GetValidInt(choice);

        if (choice == 1) AppendToFileB(filename);
        else if (choice == 2) PrintFileB(filename);
        else if (choice == 3) {
            PhysicalSortB(filename);
            cout << "Файл успішно відсортовано.\n";
        }
        else if (choice == 4) {
            CreateSortedIndexB(filename, idxFilename);
            PrintIndexFileB(idxFilename);
        }
        else if (choice == 5) {
            int tPhys, tSpec, pos;
            char tSur[50];
            cout << "Шукана оцінка з фізики: "; GetValidInt(tPhys);
            cout << "Шукана спеціальність: "; GetValidInt(tSpec);
            cout << "Шукане прізвище: "; cin >> tSur;

            CreateSortedIndexB(filename, idxFilename); 

            if (BinarySearchB(idxFilename, tPhys, tSpec, tSur, pos)) {
                cout << "\nСТУДЕНТА ЗНАЙДЕНО (Позиція запису: " << pos << ")!\n";
                ifstream f(filename, ios::binary);
                StudentB st;
                f.seekg(pos * sizeof(StudentB));
                f.read((char*)&st, sizeof(StudentB));
                cout << "-> " << st.surname << " | Спец: " << st.specialty << " | Фізика: " << st.gradePhysics << "\n";
            }
            else {
                cout << "\nСтудента не знайдено.\n";
            }
        }
    } while (choice != 0);

    return 0;
}