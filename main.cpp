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
    char status;           
    int  marks[MAX_MARKS];
};
 
//  Структура узла бинарного дерева (BST) 
struct TreeNode {
    char key[100];         
    int  recordIndex;      
    TreeNode* left;        
    TreeNode* right;       
    int height;            
};

TreeNode* bstRoot = nullptr;   


// =====================================================
// ЗАДАНИЕ 3: Структура узла линейного списка
// =====================================================
struct ListNode {
    char key[100];         // Ключ (Фамилия + Имя)
    float gpa;             // Второй ключ (GPA)
    int  recordIndex;      // Индекс записи в массиве
    ListNode* next;        // Указатель на следующий узел
};

// Головы списков
ListNode* listHeadByName = nullptr;
ListNode* listHeadByGPA = nullptr;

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
bool isIdUnique(int id);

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
int   readInt(const char* message);
int   readIntInRange(const char* msg, int minVal, int maxVal);
void  printStudent(const Student& s, int index);

// Для поиска
int compareByName(int idx, const char* surname, const char* name);
void sortIndexByNameInternal();
int  binarySearchNameRecursive(int left, int right, const char* surname, const char* name);
 
// Прототипы функций бинарного дерева (BST) 
void makeKey(char* key, const char* surname, const char* name);

// Построение индекса - бинарного дерева
TreeNode* createNode(const char* key, int index);
int getHeight(TreeNode* node);
int getBalance(TreeNode* node);
TreeNode* rotateRight(TreeNode* y);
TreeNode* rotateLeft(TreeNode* x);
TreeNode* insertNode(TreeNode* node, const char* key, int index);
void buildBSTIndex();

// Вывод по возрастанию и убыванию
void inorderAsc(TreeNode* node);
void inorderDesc(TreeNode* node);
void displaySortedAscBST();
void displaySortedDescBST();

// Поиск по индексу (рекурсивный и итерационный)
TreeNode* searchBSTRecursive(TreeNode* node, const char* key);
TreeNode* searchBSTIterative(TreeNode* root, const char* key);
void searchByNameBSTRecursive();
void searchByNameBSTIterative();

// Удаление записи с изменением индекса
TreeNode* findMin(TreeNode* node);
TreeNode* deleteNodeBST(TreeNode* node, const char* key);
void deleteStudentWithBST();

// Редактирование с перестройкой индекса
void editStudentWithBST();

// Освобождение памяти
void freeTree(TreeNode* node);


int main() {
    setlocale(LC_ALL, "Russian");
    inputFromConsole();
    return 0;
}


void inputFromConsole() {
    int choice;
    do {
        cout << "\n=============== МЕНЮ ===============\n";
        cout << "--- Задание 1 (массивы-индексы) ---\n";
        cout << "1.  Ввод студента с клавиатуры\n";
        cout << "2.  Показать данные в порядке ввода\n";
        cout << "3.  Сохранить в файл\n";
        cout << "4.  Загрузить из файла\n";
        cout << "5.  Построить индексы-массивы\n";
        cout << "6.  Сортировка по ФИО (массив)\n";
        cout << "7.  Сортировка по GPA (массив)\n";
        cout << "8.  Сортировка по возрасту (массив)\n";
        cout << "9.  Поиск по ФИО итерационный (массив)\n";
        cout << "10. Поиск по ФИО рекурсивный (массив)\n";
        cout << "11. Редактирование\n";
        cout << "12. Удалить запись\n";
        cout << "--- Задание 2 (бинарное дерево) ---\n";
        cout << "13. Построить индекс BST (п.5)\n";
        cout << "14. Вывод по ВОЗРАСТАНИЮ - BST (п.6)\n";
        cout << "15. Вывод по УБЫВАНИЮ - BST (п.6)\n";
        cout << "16. Поиск рекурсивный - BST (п.7)\n";
        cout << "17. Поиск итерационный - BST (п.7)\n";
        cout << "18. Удаление с BST (п.8)\n";
        cout << "19. Редактирование с BST (п.9)\n";
        cout << "--- Задание 3 (Линейный список) ---\n";
        cout << "20. Построить линейные списки\n";
        cout << "21. Обход по ФИО (итеративный)\n";
        cout << "22. Обход по ФИО (рекурсивный)\n";
        cout << "23. Обход по GPA (итеративный)\n";
        cout << "24. Обход по GPA (рекурсивный)\n";
        cout << "25. Поиск по ФИО в списке\n";
        cout << "26. Поиск по GPA в списке\n";
        cout << "27. Удаление из списка\n";
        cout << "0.  Выход\n";
        cout << "====================================\n";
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
                cout << "В массиве уже есть студенты. "
                    "Рекомендуется загружать при пустом массиве.\n";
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
            cout << "Индексы-массивы построены.\n";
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
        // ЗАДАНИЕ 2: Бинарное дерево (пункты 13-19)
        case 13:
            if (!isStudentExists()) break;
            buildBSTIndex();
            break;
        case 14:
            if (!isStudentExists()) break;
            displaySortedAscBST();
            break;
        case 15:
            if (!isStudentExists()) break;
            displaySortedDescBST();
            break;
        case 16:
            if (!isStudentExists()) break;
            searchByNameBSTRecursive();
            break;
        case 17:
            if (!isStudentExists()) break;
            searchByNameBSTIterative();
            break;
        case 18:
            if (!isStudentExists()) break;
            deleteStudentWithBST();
            break;
        case 19:
            if (!isStudentExists()) break;

        // === ЗАДАНИЕ 3: Линейный список ===
        case 20:
            buildListIndex();
            break;
        case 21:
            traverseListByNameIterative();
            break;
        case 22:
            traverseListByNameRecursive();
            break;
        case 23:
            traverseListByGPAIterative();
            break;
        case 24:
            traverseListByGPARecursive();
            break;
        case 25:
            searchInListByName();
            break;
        case 26:
            searchInListByGPA();
            break;
        case 27:
            deleteStudentFromList();
            break;
            editStudentWithBST();
            break;
        case 0:
            freeTree(bstRoot);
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
    string warning = "Ошибка ввода: введите число (без букв, знаков и т.д.).\n";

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

// Чтение целого числа
int readInt(const char* message) {
    char buf[100];
    while (true) {
        if (strlen(message) > 0) cout << message;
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

// Чтение числа в заданном диапазоне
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
        cout << "Нет ни одного студента. Сначала добавьте данные.\n";
        return false;
    }
    return true;
}

// Проверка уникальности ID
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
    cout << "Индекс #" << index << "\n";
    cout << "ID: " << s.id << "\n";
    cout << "Фамилия: " << s.surname << "\n";
    cout << "Имя: " << s.name << "\n";
    cout << "Группа: " << s.group << "\n";
    cout << "Год рождения: " << s.birthYear << "\n";
    cout << "Статус: " << (s.status == 'X' ? "Удалён" : "Активен") << "\n";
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
        newId = readInt("ID (целое число): ");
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

    cout << "Нужно ввести " << MAX_MARKS << " оценок (1-10).\n";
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
    cout << "Студент добавлен.\n";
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
            cout << "Студент с ID " << id << " помечен как удалённый.\n";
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

    cout << "Редактируемый студент:\n";
    printStudent(student, idx);

    // Изменение ID (по желанию)
    cout << "Изменить ID? (1 - да, 0 - нет): ";
    int changeId = readInt("");
    if (changeId == 1) {
        int newId;
        while (true) {
            newId = readInt("Новый ID: ");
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

    cout << "Запись обновлена.\n";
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

    // Сначала пишем количество студентов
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
        // Статус (один символ)
        out << s.status << '\n';
        // Оценки (10 штук в одну строку)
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
    in.ignore(10000, '\n');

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
        in.ignore(10000, '\n');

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

        // Статус (символ)
        in >> s.status;

        // Оценки
        for (int j = 0; j < MAX_MARKS; ++j) {
            in >> s.marks[j];
        }

        // GPA
        in >> s.gpa;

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

// =====================================================
// ЗАДАНИЕ 2: РЕАЛИЗАЦИЯ ФУНКЦИЙ БИНАРНОГО ДЕРЕВА (BST)
// =====================================================

// Формирование ключа из фамилии и имени
void makeKey(char* key, const char* surname, const char* name) {
    strcpy_s(key, 100, surname);
    strcat_s(key, 100, " ");
    strcat_s(key, 100, name);
}

// Создание нового узла
TreeNode* createNode(const char* key, int index) {
    TreeNode* node = new TreeNode;
    strcpy_s(node->key, 100, key);
    node->recordIndex = index;
    node->left = nullptr;
    node->right = nullptr;
    node->height = 1;
    return node;
}

// Получение высоты узла
int getHeight(TreeNode* node) {
    if (node == nullptr) return 0;
    return node->height;
}

// Вычисление баланса узла (для AVL)
int getBalance(TreeNode* node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Правый поворот (для балансировки AVL)
TreeNode* rotateRight(TreeNode* y) {
    TreeNode* x = y->left;
    TreeNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// Левый поворот (для балансировки AVL)
TreeNode* rotateLeft(TreeNode* x) {
    TreeNode* y = x->right;
    TreeNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// Вставка узла с балансировкой AVL
TreeNode* insertNode(TreeNode* node, const char* key, int index) {
    if (node == nullptr) {
        return createNode(key, index);
    }

    int cmp = strcmp(key, node->key);

    if (cmp < 0) {
        node->left = insertNode(node->left, key, index);
    } else if (cmp > 0) {
        node->right = insertNode(node->right, key, index);
    } else {
        // Дубликаты: вставляем в правое поддерево
        node->right = insertNode(node->right, key, index);
        return node;
    }

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    // Left Left Case
    if (balance > 1 && strcmp(key, node->left->key) < 0) {
        return rotateRight(node);
    }

    // Right Right Case
    if (balance < -1 && strcmp(key, node->right->key) > 0) {
        return rotateLeft(node);
    }

    // Left Right Case
    if (balance > 1 && strcmp(key, node->left->key) > 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right Left Case
    if (balance < -1 && strcmp(key, node->right->key) < 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

// Освобождение памяти дерева
void freeTree(TreeNode* node) {
    if (node == nullptr) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

// ПУНКТ 5: Построение BST индекса
void buildBSTIndex() {
    freeTree(bstRoot);
    bstRoot = nullptr;

    for (int i = 0; i < studentsCount; ++i) {
        if (!students[i].deleted) {
            char key[100];
            makeKey(key, students[i].surname, students[i].name);
            bstRoot = insertNode(bstRoot, key, i);
        }
    }

    cout << "Индекс (бинарное дерево AVL) построен.\n";
}

// Обход по возрастанию 
void inorderAsc(TreeNode* node) {
    if (node == nullptr) return;

    inorderAsc(node->left);

    int idx = node->recordIndex;
    if (!students[idx].deleted) {
        printStudent(students[idx], idx);
    }

    inorderAsc(node->right);
}

// Обход по убыванию
void inorderDesc(TreeNode* node) {
    if (node == nullptr) return;

    inorderDesc(node->right);

    int idx = node->recordIndex;
    if (!students[idx].deleted) {
        printStudent(students[idx], idx);
    }

    inorderDesc(node->left);
}

void displaySortedAscBST() {
    if (bstRoot == nullptr) {
        cout << "Индекс BST не построен. Сначала выберите пункт 13.\n";
        return;
    }
    cout << "\n=== Список студентов ПО ВОЗРАСТАНИЮ (BST) ===\n";
    inorderAsc(bstRoot);
}

void displaySortedDescBST() {
    if (bstRoot == nullptr) {
        cout << "Индекс BST не построен. Сначала выберите пункт 13.\n";
        return;
    }
    cout << "\n=== Список студентов ПО УБЫВАНИЮ (BST) ===\n";
    inorderDesc(bstRoot);
}

// Рекурсивный поиск в BST
TreeNode* searchBSTRecursive(TreeNode* node, const char* key) {
    if (node == nullptr) return nullptr;

    int cmp = strcmp(key, node->key);

    if (cmp == 0) {
        return node;
    } else if (cmp < 0) {
        return searchBSTRecursive(node->left, key);
    } else {
        return searchBSTRecursive(node->right, key);
    }
}

// Итерационный поиск в BST
TreeNode* searchBSTIterative(TreeNode* root, const char* key) {
    TreeNode* current = root;

    while (current != nullptr) {
        int cmp = strcmp(key, current->key);

        if (cmp == 0) {
            return current;
        } else if (cmp < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return nullptr;
}

void searchByNameBSTRecursive() {
    if (bstRoot == nullptr) {
        cout << "Индекс BST не построен. Сначала выберите пункт 13.\n";
        return;
    }

    char surname[50], name[50];
    cout << "Введите фамилию для поиска: ";
    cin.getline(surname, 50);
    cout << "Введите имя для поиска: ";
    cin.getline(name, 50);

    char key[100];
    makeKey(key, surname, name);

    TreeNode* result = searchBSTRecursive(bstRoot, key);

    if (result == nullptr) {
        cout << "Студент не найден.\n";
    } else {
        cout << "Студент найден (рекурсивный BST):\n";
        printStudent(students[result->recordIndex], result->recordIndex);
    }
}

void searchByNameBSTIterative() {
    if (bstRoot == nullptr) {
        cout << "Индекс BST не построен. Сначала выберите пункт 13.\n";
        return;
    }

    char surname[50], name[50];
    cout << "Введите фамилию для поиска: ";
    cin.getline(surname, 50);
    cout << "Введите имя для поиска: ";
    cin.getline(name, 50);

    char key[100];
    makeKey(key, surname, name);

    TreeNode* result = searchBSTIterative(bstRoot, key);

    if (result == nullptr) {
        cout << "Студент не найден.\n";
    } else {
        cout << "Студент найден (итерационный BST):\n";
        printStudent(students[result->recordIndex], result->recordIndex);
    }
}

// Найти минимальный узел
TreeNode* findMin(TreeNode* node) {
    TreeNode* current = node;
    while (current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// Удаление узла из AVL-дерева
TreeNode* deleteNodeBST(TreeNode* node, const char* key) {
    if (node == nullptr) return nullptr;

    int cmp = strcmp(key, node->key);

    if (cmp < 0) {
        node->left = deleteNodeBST(node->left, key);
    } else if (cmp > 0) {
        node->right = deleteNodeBST(node->right, key);
    } else {
        // Узел найден
        if (node->left == nullptr) {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == nullptr) {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode* temp = findMin(node->right);
        strcpy_s(node->key, 100, temp->key);
        node->recordIndex = temp->recordIndex;
        node->right = deleteNodeBST(node->right, temp->key);
    }

    if (node == nullptr) return nullptr;

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0)
        return rotateRight(node);

    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0)
        return rotateLeft(node);

    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void deleteStudentWithBST() {
    if (bstRoot == nullptr) {
        cout << "Индекс BST не построен. Сначала выберите пункт 13.\n";
        return;
    }

    char surname[50], name[50];
    cout << "Введите фамилию студента для удаления: ";
    cin.getline(surname, 50);
    cout << "Введите имя студента для удаления: ";
    cin.getline(name, 50);

    char key[100];
    makeKey(key, surname, name);

    TreeNode* found = searchBSTIterative(bstRoot, key);

    if (found == nullptr) {
        cout << "Студент не найден.\n";
        return;
    }

    int idx = found->recordIndex;

    cout << "Выберите тип удаления:\n";
    cout << "1. Пометить как удалённый (можно восстановить)\n";
    cout << "2. Физическое удаление из дерева\n";
    int choice = readIntInRange("Ваш выбор: ", 1, 2);

    if (choice == 1) {
        students[idx].deleted = true;
        students[idx].status = 'X';
        cout << "Студент помечен как удалённый.\n";
    } else {
        bstRoot = deleteNodeBST(bstRoot, key);
        students[idx].deleted = true;
        students[idx].status = 'X';
        cout << "Студент удалён из массива и из индекса BST.\n";
    }
}

// Редактирование с перестройкой индекса
void editStudentWithBST() {
    if (bstRoot == nullptr) {
        cout << "Индекс BST не построен. Сначала выберите пункт 13.\n";
        return;
    }

    char surname[50], name[50];
    cout << "Введите фамилию студента для редактирования: ";
    cin.getline(surname, 50);
    cout << "Введите имя студента для редактирования: ";
    cin.getline(name, 50);

    char oldKey[100];
    makeKey(oldKey, surname, name);

    TreeNode* found = searchBSTIterative(bstRoot, oldKey);

    if (found == nullptr) {
        cout << "Студент не найден.\n";
        return;
    }

    int idx = found->recordIndex;
    Student& student = students[idx];

    cout << "Редактируемый студент:\n";
    printStudent(student, idx);

    char oldSurname[50], oldName[50];
    strcpy_s(oldSurname, 50, student.surname);
    strcpy_s(oldName, 50, student.name);

    cout << "Новое имя (Enter чтобы оставить): ";
    char newName[50];
    cin.getline(newName, 50);
    if (strlen(newName) > 0) {
        strcpy_s(student.name, 50, newName);
    }

    cout << "Новая фамилия (Enter чтобы оставить): ";
    char newSurname[50];
    cin.getline(newSurname, 50);
    if (strlen(newSurname) > 0) {
        strcpy_s(student.surname, 50, newSurname);
    }

    cout << "Новая группа (Enter чтобы оставить): ";
    char newGroup[20];
    cin.getline(newGroup, 20);
    if (strlen(newGroup) > 0) {
        strcpy_s(student.group, 20, newGroup);
    }

    cout << "Изменить год рождения? (1 - да, 0 - нет): ";
    if (readInt("") == 1) {
        student.birthYear = readIntInRange("Новый год рождения (1920-2010): ", 1920, 2010);
    }

    cout << "Изменить оценки? (1 - да, 0 - нет): ";
    if (readInt("") == 1) {
        for (int i = 0; i < MAX_MARKS; i++) {
            student.marks[i] = readIntInRange("Оценка (1-10): ", 1, MAX_VALUE_MARK);
        }
        float sum = 0.0f;
        for (int i = 0; i < MAX_MARKS; ++i) {
            sum += student.marks[i];
        }
        student.gpa = sum / MAX_MARKS;
    }

    // Проверяем, изменился ли ключ
    if (strcmp(oldSurname, student.surname) != 0 ||
        strcmp(oldName, student.name) != 0) {

        cout << "Ключ изменился. Перестраиваем индекс BST...\n";

        bstRoot = deleteNodeBST(bstRoot, oldKey);

        char newKey[100];
        makeKey(newKey, student.surname, student.name);
        bstRoot = insertNode(bstRoot, newKey, idx);

        cout << "Индекс BST перестроен.\n";
    }

    cout << "Запись обновлена.\n";
}

// =====================================================
// ЗАДАНИЕ 3: Функции для линейного списка
// =====================================================

// Формирование ключа из фамилии и имени
void makeKeyList(char* key, const char* surname, const char* name) {
    strcpy_s(key, 100, surname);
    strcat_s(key, 100, " ");
    strcat_s(key, 100, name);
}

// Создание узла списка
ListNode* createListNode(int index) {
    ListNode* node = new ListNode;
    makeKeyList(node->key, students[index].surname, students[index].name);
    node->gpa = students[index].gpa;
    node->recordIndex = index;
    node->next = nullptr;
    return node;
}

// Освобождение памяти списка
void freeList(ListNode*& head) {
    while (head != nullptr) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// ИТЕРАТИВНАЯ вставка по ФИО (по возрастанию)
ListNode* insertByNameIterative(ListNode* head, ListNode* newNode) {
    if (head == nullptr || strcmp(newNode->key, head->key) < 0) {
        newNode->next = head;
        return newNode;
    }
    ListNode* current = head;
    while (current->next != nullptr && strcmp(current->next->key, newNode->key) < 0) {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
    return head;
}

// РЕКУРСИВНАЯ вставка по ФИО (по возрастанию)
ListNode* insertByNameRecursive(ListNode* head, ListNode* newNode) {
    if (head == nullptr || strcmp(newNode->key, head->key) < 0) {
        newNode->next = head;
        return newNode;
    }
    head->next = insertByNameRecursive(head->next, newNode);
    return head;
}

// ИТЕРАТИВНАЯ вставка по GPA (по убыванию)
ListNode* insertByGPAIterative(ListNode* head, ListNode* newNode) {
    if (head == nullptr || newNode->gpa > head->gpa) {
        newNode->next = head;
        return newNode;
    }
    ListNode* current = head;
    while (current->next != nullptr && current->next->gpa >= newNode->gpa) {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
    return head;
}

// РЕКУРСИВНАЯ вставка по GPA (по убыванию)
ListNode* insertByGPARecursive(ListNode* head, ListNode* newNode) {
    if (head == nullptr || newNode->gpa > head->gpa) {
        newNode->next = head;
        return newNode;
    }
    head->next = insertByGPARecursive(head->next, newNode);
    return head;
}

// Построение индексов (списков)
void buildListIndex() {
    freeList(listHeadByName);
    freeList(listHeadByGPA);
    for (int i = 0; i < studentsCount; ++i) {
        if (!students[i].deleted) {
            ListNode* nodeByName = createListNode(i);
            listHeadByName = insertByNameIterative(listHeadByName, nodeByName);
            ListNode* nodeByGPA = createListNode(i);
            listHeadByGPA = insertByGPAIterative(listHeadByGPA, nodeByGPA);
        }
    }
    cout << "Линейные списки построены:\n";
    cout << "  - Список по ФИО (по возрастанию)\n";
    cout << "  - Список по GPA (по убыванию)\n";
}

// ИТЕРАТИВНЫЙ обход по ФИО
void traverseListByNameIterative() {
    if (listHeadByName == nullptr) {
        cout << "Список не построен. Сначала выберите пункт 20.\n";
        return;
    }
    cout << "\n=== Список по ФИО (итеративный обход) ===\n";
    ListNode* current = listHeadByName;
    int count = 0;
    while (current != nullptr) {
        int idx = current->recordIndex;
        if (!students[idx].deleted) {
            printStudent(students[idx], idx);
            count++;
        }
        current = current->next;
    }
    cout << "\nВсего записей: " << count << "\n";
}

// Вспомогательная для рекурсивного обхода по ФИО
void traverseListByNameRecursiveHelper(ListNode* node, int& count) {
    if (node == nullptr) return;
    int idx = node->recordIndex;
    if (!students[idx].deleted) {
        printStudent(students[idx], idx);
        count++;
    }
    traverseListByNameRecursiveHelper(node->next, count);
}

// РЕКУРСИВНЫЙ обход по ФИО
void traverseListByNameRecursive() {
    if (listHeadByName == nullptr) {
        cout << "Список не построен. Сначала выберите пункт 20.\n";
        return;
    }
    cout << "\n=== Список по ФИО (рекурсивный обход) ===\n";
    int count = 0;
    traverseListByNameRecursiveHelper(listHeadByName, count);
    cout << "\nВсего записей: " << count << "\n";
}

// ИТЕРАТИВНЫЙ обход по GPA
void traverseListByGPAIterative() {
    if (listHeadByGPA == nullptr) {
        cout << "Список не построен. Сначала выберите пункт 20.\n";
        return;
    }
    cout << "\n=== Список по GPA (итеративный обход) ===\n";
    ListNode* current = listHeadByGPA;
    int count = 0;
    while (current != nullptr) {
        int idx = current->recordIndex;
        if (!students[idx].deleted) {
            printStudent(students[idx], idx);
            count++;
        }
        current = current->next;
    }
    cout << "\nВсего записей: " << count << "\n";
}

// Вспомогательная для рекурсивного обхода по GPA
void traverseListByGPARecursiveHelper(ListNode* node, int& count) {
    if (node == nullptr) return;
    int idx = node->recordIndex;
    if (!students[idx].deleted) {
        printStudent(students[idx], idx);
        count++;
    }
    traverseListByGPARecursiveHelper(node->next, count);
}

// РЕКУРСИВНЫЙ обход по GPA
void traverseListByGPARecursive() {
    if (listHeadByGPA == nullptr) {
        cout << "Список не построен. Сначала выберите пункт 20.\n";
        return;
    }
    cout << "\n=== Список по GPA (рекурсивный обход) ===\n";
    int count = 0;
    traverseListByGPARecursiveHelper(listHeadByGPA, count);
    cout << "\nВсего записей: " << count << "\n";
}

// ИТЕРАТИВНЫЙ поиск по ФИО
ListNode* searchListByNameIterative(ListNode* head, const char* key) {
    ListNode* current = head;
    while (current != nullptr) {
        int cmp = strcmp(key, current->key);
        if (cmp == 0) return current;
        else if (cmp < 0) return nullptr;
        current = current->next;
    }
    return nullptr;
}

// РЕКУРСИВНЫЙ поиск по ФИО
ListNode* searchListByNameRecursive(ListNode* head, const char* key) {
    if (head == nullptr) return nullptr;
    int cmp = strcmp(key, head->key);
    if (cmp == 0) return head;
    else if (cmp < 0) return nullptr;
    return searchListByNameRecursive(head->next, key);
}

// Поиск по ФИО (интерфейс)
void searchInListByName() {
    if (listHeadByName == nullptr) {
        cout << "Список не построен. Сначала выберите пункт 20.\n";
        return;
    }
    char surname[50], name[50];
    cout << "Введите фамилию: ";
    cin.getline(surname, 50);
    cout << "Введите имя: ";
    cin.getline(name, 50);
    char key[100];
    makeKeyList(key, surname, name);
    cout << "\n1. Итеративный поиск\n2. Рекурсивный поиск\n";
    int choice = readIntInRange("Выбор: ", 1, 2);
    ListNode* result = nullptr;
    if (choice == 1) {
        result = searchListByNameIterative(listHeadByName, key);
        cout << "\n=== Результат (итеративный поиск) ===\n";
    } else {
        result = searchListByNameRecursive(listHeadByName, key);
        cout << "\n=== Результат (рекурсивный поиск) ===\n";
    }
    if (result == nullptr) {
        cout << "Студент не найден.\n";
    } else {
        printStudent(students[result->recordIndex], result->recordIndex);
    }
}

// Поиск по GPA (интерфейс)
void searchInListByGPA() {
    if (listHeadByGPA == nullptr) {
        cout << "Список не построен. Сначала выберите пункт 20.\n";
        return;
    }
    cout << "Введите GPA для поиска: ";
    char buf[20];
    cin.getline(buf, 20);
    float searchGPA = (float)atof(buf);
    cout << "\n=== Результаты поиска по GPA = " << searchGPA << " ===\n";
    ListNode* current = listHeadByGPA;
    bool found = false;
    while (current != nullptr) {
        if (fabs(current->gpa - searchGPA) < 0.01f) {
            int idx = current->recordIndex;
            if (!students[idx].deleted) {
                printStudent(students[idx], idx);
                found = true;
            }
        }
        current = current->next;
    }
    if (!found) {
        cout << "Студенты с GPA = " << searchGPA << " не найдены.\n";
    }
}

// ИТЕРАТИВНОЕ удаление по ФИО
ListNode* deleteFromListByNameIterative(ListNode* head, const char* key) {
    if (head == nullptr) return nullptr;
    if (strcmp(head->key, key) == 0) {
        ListNode* temp = head->next;
        delete head;
        return temp;
    }
    ListNode* current = head;
    while (current->next != nullptr) {
        if (strcmp(current->next->key, key) == 0) {
            ListNode* toDelete = current->next;
            current->next = toDelete->next;
            delete toDelete;
            return head;
        }
        current = current->next;
    }
    return head;
}

// РЕКУРСИВНОЕ удаление по ФИО
ListNode* deleteFromListByNameRecursive(ListNode* head, const char* key) {
    if (head == nullptr) return nullptr;
    if (strcmp(head->key, key) == 0) {
        ListNode* temp = head->next;
        delete head;
        return temp;
    }
    head->next = deleteFromListByNameRecursive(head->next, key);
    return head;
}

// Удаление из списка по индексу (для GPA)
ListNode* deleteFromListByIndex(ListNode* head, int recordIndex) {
    if (head == nullptr) return nullptr;
    if (head->recordIndex == recordIndex) {
        ListNode* temp = head->next;
        delete head;
        return temp;
    }
    ListNode* current = head;
    while (current->next != nullptr) {
        if (current->next->recordIndex == recordIndex) {
            ListNode* toDelete = current->next;
            current->next = toDelete->next;
            delete toDelete;
            return head;
        }
        current = current->next;
    }
    return head;
}

// Удаление студента из списков (интерфейс)
void deleteStudentFromList() {
    if (listHeadByName == nullptr) {
        cout << "Список не построен. Сначала выберите пункт 20.\n";
        return;
    }
    char surname[50], name[50];
    cout << "Введите фамилию студента для удаления: ";
    cin.getline(surname, 50);
    cout << "Введите имя студента для удаления: ";
    cin.getline(name, 50);
    char key[100];
    makeKeyList(key, surname, name);
    ListNode* found = searchListByNameIterative(listHeadByName, key);
    if (found == nullptr) {
        cout << "Студент не найден.\n";
        return;
    }
    int idx = found->recordIndex;
    cout << "Найден студент:\n";
    printStudent(students[idx], idx);
    cout << "\n1. Итеративное удаление\n2. Рекурсивное удаление\n";
    int choice = readIntInRange("Выбор: ", 1, 2);
    students[idx].deleted = true;
    students[idx].status = 'X';
    if (choice == 1) {
        listHeadByName = deleteFromListByNameIterative(listHeadByName, key);
        cout << "Удалено итеративно из списка по ФИО.\n";
    } else {
        listHeadByName = deleteFromListByNameRecursive(listHeadByName, key);
        cout << "Удалено рекурсивно из списка по ФИО.\n";
    }
    listHeadByGPA = deleteFromListByIndex(listHeadByGPA, idx);
    cout << "Удалено из списка по GPA.\n";
}

