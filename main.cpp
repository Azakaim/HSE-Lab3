#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <cctype>
#include <sstream>


using namespace std;

const int MAX_STUDENTS = 100;
const int MAX_MARKS = 10;
const int MAX_VALUE_MARK = 10;

struct Student {
    int  id;
    char name[50];
    char surname[50];
    char group[20];
    int  birthYear;
    bool deleted;
    float gpa;
    char status;          // 'A' активен, 'X' исключен
    int  marks[MAX_MARKS];
};

Student students[MAX_STUDENTS];
int studentsCount = 0;

// Индексы
int indexByName[MAX_STUDENTS];
int indexByGPA[MAX_STUDENTS];
int indexByAge[MAX_STUDENTS];
int indexByEnterToArray[MAX_STUDENTS];

// Прототипы
void inputFromConsole();

void addStudent();
void fillingDataAboutStudent();
void deleteStudent();
void editStudent();
void displayAllStudents();

bool isStudentExists();
bool isIdUnique(int id);  // *** проверка ID ***

void createIndexeByName();
void createIndexeByGPA();
void createIndexeByAge();
void createIndexeByEnterToArray();

void sortStudentsByName();
void sortStudentsByGPA();
void sortStudentsByAge();
void sortStudentsByEnterToArray();

void saveToFile();
void loadFromFile();

void calculateGPA();

void searchStudentByNameIterative();
void searchStudentByNameRecursive();

// Вспомогательные
static string trimStr(const char* s);
bool  isDigits(const string& t);
int   readInt(const char* message);      // просто читаем целое
int   readIntInRange(const char* msg, int minVal, int maxVal); // с диапазоном
void  printStudent(const Student& s, int index);

// Для поиска
int compareByName(int idx, const char* surname, const char* name);
void sortIndexByNameInternal();
int  binarySearchNameRecursive(int left, int right, const char* surname, const char* name);
 

int main() {
    setlocale(LC_ALL, "Russian");
    inputFromConsole();
    return 0;
}
 

void inputFromConsole() {
    int choice;
    do {
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Ввод записей с клавиатуры\n";
        cout << "2. Показать записи в порядке ввода\n";
        cout << "3. Записать в файл (перезаписать)\n";
        cout << "4. Прочитать из файла\n";
        cout << "5. Построить индексы\n";
        cout << "6. Сортировать по ФИО \n";
        cout << "7. Сортировать по рейтингу  \n";
        cout << "8. Сортировать по возрасту  \n";
        cout << "9. Поиск по ФИО (итерационный)\n";
        cout << "10. Поиск по ФИО (рекурсивный)\n";
        cout << "11. Редактирование\n";
        cout << "12. Удалить запись\n";
        cout << "0. Выход\n";
        cout << "Ваш выбор: ";
        choice = readInt("");

        switch (choice) {
        case 1:
            addStudent();
            break;
        case 2:
            if (!isStudentExists()) break;
            displayAllStudents();
            break;
        case 3:
            if (!isStudentExists()) break;
            saveToFile();
            break;
        case 4:
            if (isStudentExists()) {
                cout << "В памяти уже есть студенты. "
                    "Перезапустите программу или не загружайте поверх.\n";
                break;
            }
            loadFromFile();
            break;
        case 5:
            if (!isStudentExists()) break;
            createIndexeByName();
            createIndexeByAge();
            createIndexeByEnterToArray();
            createIndexeByGPA();
            cout << "Индексы построены.\n";
            break;
        case 6:
            if (!isStudentExists()) break;
            sortStudentsByName();
            break;
        case 7:
            if (!isStudentExists()) break;
            sortStudentsByGPA();
            break;
        case 8:
            if (!isStudentExists()) break;
            sortStudentsByAge();
            break;
        case 9:
            if (!isStudentExists()) break;
            searchStudentByNameIterative();
            break;
        case 10:
            if (!isStudentExists()) break;
            searchStudentByNameRecursive();
            break;
        case 11:
            if (!isStudentExists()) break;
            editStudent();
            break;
        case 12:
            if (!isStudentExists()) break;
            deleteStudent();
            break;
        case 0:
            cout << "Выход...\n";
            break;
        default:
            cout << "Неверный пункт меню\nПопробуйте снова\n";
        }
    } while (choice != 0);
}
 
static string trimStr(const char* s) {
    string str(s ? s : "");
    size_t start = 0;
    while (start < str.size() && isspace((unsigned char)str[start])) ++start;
    size_t end = str.size();
    while (end > start && isspace((unsigned char)str[end - 1])) --end;
    return str.substr(start, end - start);
}

bool isDigits(const string& t) {
    string warning = "Ошибка ввода: Введите цифры (без букв, точек и т.п.).\n";

    if (t.empty()) {
        cout << warning;
        return false;
    }

    for (size_t i = 0; i < t.size(); ++i) {
        if (!isdigit((unsigned char)t[i])) {
            cout << warning;
            return false;
        }
    }
    return true;
}

// просто читаем любое целое (без проверки диапазона)
int readInt(const char* message) {
    char buf[100];
    while (true) {
        cout << message;
        cin.getline(buf, 100);
        string t = trimStr(buf);

        if (!isDigits(t)) {
            continue;
        }

        int value = 0;
        for (size_t i = 0; i < t.size(); ++i) {
            value = value * 10 + (t[i] - '0');
        }
        return value;
    }
}

// читаем целое и проверяем диапазон
int readIntInRange(const char* msg, int minVal, int maxVal) {
    while (true) {
        int v = readInt(msg);
        if (v < minVal || v > maxVal) {
            cout << "Число должно быть в диапазоне [" << minVal << "; " << maxVal << "].\n";
            continue;
        }
        return v;
    }
}
 

bool isStudentExists() {
    if (studentsCount == 0) {
        cout << "Нет ни одного студента. Сначала введите данные.\n";
        return false;
    }
    return true;
}

// проверка уникальности ID
bool isIdUnique(int id) {
    for (int i = 0; i < studentsCount; ++i) {
        if (!students[i].deleted && students[i].id == id) {
            return false;
        }
    }
    return true;
}

void printStudent(const Student& s, int index) {
    cout << "-------------------------\n";
    cout << "Запись #" << index << "\n";
    cout << "ID: " << s.id << "\n";
    cout << "Фамилия: " << s.surname << "\n";
    cout << "Имя: " << s.name << "\n";
    cout << "Группа: " << s.group << "\n";
    cout << "Год рождения: " << s.birthYear << "\n";
    cout << "Статус: " << (s.status == 'X' ? "Исключен" : "Активен") << "\n";
    cout << "Оценки: ";
    for (int i = 0; i < MAX_MARKS; ++i) {
        cout << s.marks[i] << " ";
    }
    cout << "\nСредний балл (GPA): " << s.gpa << "\n";
}
 

void addStudent() {
    if (studentsCount >= MAX_STUDENTS) {
        cout << "Массив переполнен\n";
        return;
    }
    fillingDataAboutStudent();
}

void fillingDataAboutStudent() {
    if (studentsCount >= MAX_STUDENTS) {
        cout << "Массив переполнен\n";
        return;
    }

    Student student;

    // ID с проверкой уникальности
    int newId;
    while (true) {
        newId = readInt("ID (любое целое число): ");
        if (!isIdUnique(newId)) {
            cout << "Студент с таким ID уже существует. Введите другой ID.\n";
        }
        else {
            break;
        }
    }
    student.id = newId;

    cout << "Имя: ";
    cin.getline(student.name, 50);

    cout << "Фамилия: ";
    cin.getline(student.surname, 50);

    cout << "Группа: ";
    cin.getline(student.group, 20);

    // Год рождения с проверкой диапазона
    student.birthYear = readIntInRange("Год рождения (1920-2010): ", 1920, 2010);

    cout << "Будет введено " << MAX_MARKS << " оценок (1-10).\n";
    for (int i = 0; i < MAX_MARKS; i++) {
        int input_mark = readIntInRange("Оценка (1-10): ", 1, MAX_VALUE_MARK);
        student.marks[i] = input_mark;
    }

    // gpa
    float sum = 0.0f;
    for (int i = 0; i < MAX_MARKS; ++i) {
        sum += student.marks[i];
    }
    student.gpa = sum / MAX_MARKS;

    student.deleted = false;
    student.status = 'A';

    students[studentsCount++] = student;
}
 

void displayAllStudents() {
    cout << "\n=== Список студентов (в порядке ввода) ===\n";
    for (int i = 0; i < studentsCount; ++i) {
        if (!students[i].deleted) {
            printStudent(students[i], i);
        }
    }
}

void deleteStudent() {
    int id = readInt("Введите ID студента для удаления: ");

    bool found = false;
    for (int i = 0; i < studentsCount; ++i) {
        if (!students[i].deleted && students[i].id == id) {
            students[i].deleted = true;
            students[i].status = 'X';
            cout << "Студент с ID " << id << " помечен как удалён.\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Студент с таким ID не найден.\n";
    }
}

void editStudent() {
    int id = readInt("Введите ID студента для редактирования: ");

    int idx = -1;
    for (int i = 0; i < studentsCount; ++i) {
        if (!students[i].deleted && students[i].id == id) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        cout << "Студент с таким ID не найден.\n";
        return;
    }

    Student& student = students[idx];

    cout << "Редактирование студента:\n";
    printStudent(student, idx);

    // изменение ID (по желанию)
    cout << "Изменить ID? (1 - да, 0 - нет): ";
    int changeId = readInt("");
    if (changeId == 1) {
        int newId;
        while (true) {
            newId = readInt("Новый ID: ");
            // разрешаем оставить тот же ID
            if (newId == student.id) {
                break;
            }
            if (!isIdUnique(newId)) {
                cout << "Студент с таким ID уже существует. Введите другой.\n";
            }
            else {
                break;
            }
        }
        student.id = newId;
    }

    cout << "Новое имя: ";
    cin.getline(student.name, 50);

    cout << "Новая фамилия: ";
    cin.getline(student.surname, 50);

    cout << "Новая группа: ";
    cin.getline(student.group, 20);

    student.birthYear = readIntInRange("Новый год рождения (1920-2010): ", 1920, 2010);

    cout << "Изменить оценки? (1 - да, 0 - нет): ";
    int changeMarks = readInt("");
    if (changeMarks == 1) {
        for (int i = 0; i < MAX_MARKS; i++) {
            int input_mark = readIntInRange("Оценка (1-10): ", 1, MAX_VALUE_MARK);
            student.marks[i] = input_mark;
        }
    }

    float sum = 0.0f;
    for (int i = 0; i < MAX_MARKS; ++i) {
        sum += student.marks[i];
    }
    student.gpa = sum / MAX_MARKS;

    cout << "Студент обновлён.\n";
}
 
void createIndexeByName() {
    for (int i = 0; i < studentsCount; ++i) {
        indexByName[i] = i;
    }
}

void createIndexeByGPA() {
    for (int i = 0; i < studentsCount; ++i) {
        indexByGPA[i] = i;
    }
}

void createIndexeByAge() {
    for (int i = 0; i < studentsCount; ++i) {
        indexByAge[i] = i;
    }
}

void createIndexeByEnterToArray() {
    for (int i = 0; i < studentsCount; ++i) {
        indexByEnterToArray[i] = i;
    }
}
 

void sortIndexByNameInternal() {
    createIndexeByName();
    for (int i = 0; i < studentsCount - 1; ++i) {
        for (int j = 0; j < studentsCount - 1 - i; ++j) {
            int idxA = indexByName[j];
            int idxB = indexByName[j + 1];

            int cmpSurname = strcmp(students[idxA].surname, students[idxB].surname);
            if (cmpSurname > 0 ||
                (cmpSurname == 0 && strcmp(students[idxA].name, students[idxB].name) > 0)) {
                int tmp = indexByName[j];
                indexByName[j] = indexByName[j + 1];
                indexByName[j + 1] = tmp;
            }
        }
    }
}

void sortStudentsByName() {
    sortIndexByNameInternal();

    cout << "\n=== Список студентов (отсортировано по ФИО) ===\n";
    for (int i = 0; i < studentsCount; ++i) {
        int idx = indexByName[i];
        if (!students[idx].deleted) {
            printStudent(students[idx], idx);
        }
    }
}

void calculateGPA() {
    for (int i = 0; i < studentsCount; ++i) {
        if (students[i].deleted) continue;
        float sum = 0.0f;
        for (int j = 0; j < MAX_MARKS; ++j) {
            sum += students[i].marks[j];
        }
        students[i].gpa = sum / MAX_MARKS;
    }
}

void sortStudentsByGPA() {
    calculateGPA();
    createIndexeByGPA();

    for (int i = 0; i < studentsCount - 1; ++i) {
        for (int j = 0; j < studentsCount - 1 - i; ++j) {
            int idxA = indexByGPA[j];
            int idxB = indexByGPA[j + 1];

            if (students[idxA].gpa < students[idxB].gpa) {
                int tmp = indexByGPA[j];
                indexByGPA[j] = indexByGPA[j + 1];
                indexByGPA[j + 1] = tmp;
            }
        }
    }

    cout << "\n=== Список студентов (отсортировано по GPA) ===\n";
    for (int i = 0; i < studentsCount; ++i) {
        int idx = indexByGPA[i];
        if (!students[idx].deleted) {
            printStudent(students[idx], idx);
        }
    }
}

void sortStudentsByAge() {
    createIndexeByAge();

    for (int i = 0; i < studentsCount - 1; ++i) {
        for (int j = 0; j < studentsCount - 1 - i; ++j) {
            int idxA = indexByAge[j];
            int idxB = indexByAge[j + 1];

            if (students[idxA].birthYear > students[idxB].birthYear) {
                int tmp = indexByAge[j];
                indexByAge[j] = indexByAge[j + 1];
                indexByAge[j + 1] = tmp;
            }
        }
    }

    cout << "\n=== Список студентов (отсортировано по возрасту) ===\n";
    for (int i = 0; i < studentsCount; ++i) {
        int idx = indexByAge[i];
        if (!students[idx].deleted) {
            printStudent(students[idx], idx);
        }
    }
}

void sortStudentsByEnterToArray() {
    createIndexeByEnterToArray();

    cout << "\n=== Список студентов (по порядку ввода) ===\n";
    for (int i = 0; i < studentsCount; ++i) {
        int idx = indexByEnterToArray[i];
        if (!students[idx].deleted) {
            printStudent(students[idx], idx);
        }
    }
}

void saveToFile() {
    ofstream out("students.txt");
    if (!out) {
        cout << "Ошибка открытия файла для записи.\n";
        return;
    }

    // сначала пишем количество студентов
    out << studentsCount << '\n';

    for (int i = 0; i < studentsCount; ++i) {
        const Student& s = students[i];
        // ID
        out << s.id << '\n';
        // Имя, фамилия, группа
        out << s.name << '\n';
        out << s.surname << '\n';
        out << s.group << '\n';
        // Год рождения
        out << s.birthYear << '\n';
        // deleted (0/1)
        out << (s.deleted ? 1 : 0) << '\n';
        // статус (один символ)
        out << s.status << '\n';
        // оценки (10 штук в одну строку)
        for (int j = 0; j < MAX_MARKS; ++j) {
            out << s.marks[j];
            if (j + 1 < MAX_MARKS) out << ' ';
        }
        out << '\n';
        // GPA
        out << s.gpa << '\n';
    }

    out.close();
    cout << "Данные сохранены в файл students.txt\n";
}


void loadFromFile() {
    ifstream in("students.txt");
    if (!in) {
        cout << "Ошибка открытия файла для чтения.\n";
        return;
    }

    int countFromFile = 0;
    in >> countFromFile;
    in.ignore(10000, '\n'); // убрать перевод строки после числа

    if (countFromFile < 0 || countFromFile > MAX_STUDENTS) {
        cout << "Некорректное количество записей в файле.\n";
        in.close();
        return;
    }

    studentsCount = 0;

    for (int i = 0; i < countFromFile; ++i) {
        Student s;

        // ID
        in >> s.id;
        in.ignore(10000, '\n'); // убрать \n после числа

        // Имя
        in.getline(s.name, 50);

        // Фамилия
        in.getline(s.surname, 50);

        // Группа
        in.getline(s.group, 20);

        // Год рождения
        in >> s.birthYear;

        // deleted (0/1)
        int deletedFlag = 0;
        in >> deletedFlag;
        s.deleted = (deletedFlag != 0);

        // статус (символ)
        in >> s.status;

        // оценки
        for (int j = 0; j < MAX_MARKS; ++j) {
            in >> s.marks[j];
        }

        // GPA
        in >> s.gpa;

        // убрать оставшийся \n перед следующей записью
        in.ignore(10000, '\n');

        students[studentsCount++] = s;
        if (studentsCount >= MAX_STUDENTS) break;
    }

    in.close();
    cout << "Загружено " << studentsCount << " записей из файла.\n";
}

 

int compareByName(int idx, const char* surname, const char* name) {
    int c = strcmp(students[idx].surname, surname);
    if (c != 0) return c;
    return strcmp(students[idx].name, name);
}
 
void searchStudentByNameIterative() {
    sortIndexByNameInternal();

    char searchSurname[50];
    char searchName[50];

    cout << "Введите фамилию для поиска: ";
    cin.getline(searchSurname, 50);
    cout << "Введите имя для поиска: ";
    cin.getline(searchName, 50);

    int left = 0;
    int right = studentsCount - 1;
    int foundIdx = -1;

    while (left <= right) {
        int mid = (left + right) / 2;
        int idx = indexByName[mid];

        int cmp = compareByName(idx, searchSurname, searchName);

        if (cmp == 0) {
            foundIdx = idx;
            break;
        }
        else if (cmp > 0) {
            right = mid - 1;
        }
        else {
            left = mid + 1;
        }
    }

    if (foundIdx == -1) {
        cout << "Студент не найден.\n";
    }
    else {
        cout << "Студент найден:\n";
        printStudent(students[foundIdx], foundIdx);
    }
}
 
int binarySearchNameRecursive(int left, int right, const char* surname, const char* name) {
    if (left > right) return -1;

    int mid = (left + right) / 2;
    int idx = indexByName[mid];

    int cmp = compareByName(idx, surname, name);

    if (cmp == 0) {
        return idx;
    }
    else if (cmp > 0) {
        return binarySearchNameRecursive(left, mid - 1, surname, name);
    }
    else {
        return binarySearchNameRecursive(mid + 1, right, surname, name);
    }
}

void searchStudentByNameRecursive() {
    sortIndexByNameInternal();

    char searchSurname[50];
    char searchName[50];

    cout << "Введите фамилию для поиска: ";
    cin.getline(searchSurname, 50);
    cout << "Введите имя для поиска: ";
    cin.getline(searchName, 50);

    int foundIdx = binarySearchNameRecursive(0, studentsCount - 1, searchSurname, searchName);

    if (foundIdx == -1) {
        cout << "Студент не найден.\n";
    }
    else {
        cout << "Студент найден (рекурсивный поиск):\n";
        printStudent(students[foundIdx], foundIdx);
    }
}
