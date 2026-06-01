#include <iostream>
#include <string>
#include <chrono>
#include <fstream>
#include <stdexcept>

using namespace std;
using namespace chrono;

const int TABLE_SIZE = 10;

string hashTable[TABLE_SIZE];
int keys[TABLE_SIZE];

// Класс для обработки ошибок
class ErrorHandler {
public:
    static void writeErrorToFile(const string& errorMessage) {
        ofstream file("errors.txt", ios::app);

        if (file.is_open()) {
            file << "Ошибка: " << errorMessage << endl;
            file.close();
        }
        else {
            cout << "Не удалось открыть файл для записи ошибок\n";
        }
    }

    static void handleError(const exception& e) {
        cout << "Произошла ошибка: " << e.what() << endl;
        writeErrorToFile(e.what());
    }
};

// Вариант 8: метод простого сдвига
int hash1(int key) {
    if (key < 0) {
        throw invalid_argument("Ключ не может быть отрицательным");
    }

    string s = to_string(key);
    int hash = 0;

    for (char c : s) {
        hash = hash * 2 + c;
    }

    return hash % TABLE_SIZE;
}

// Вставка с обработкой коллизий и перезаписью
void insert(int key, const string& value) {
    if (value.empty()) {
        throw invalid_argument("Значение не может быть пустым");
    }

    int index = hash1(key);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (hashTable[index].empty()) {
            hashTable[index] = value;
            keys[index] = key;
            return;
        }

        if (keys[index] == key) {
            hashTable[index] = value;
            return;
        }

        index = (index + 1) % TABLE_SIZE;
    }

    throw runtime_error("Таблица заполнена, элемент не добавлен");
}

// Поиск элемента
bool search1(int key, string& value) {
    int index = hash1(key);
        
    for (int i = 0; i < TABLE_SIZE; i++) {
        
        if (hashTable[index].empty()) {
            throw runtime_error(
                "Ошибка поиска: ячейка с индексом " + to_string(index) + " пустая"
            );
        }

        if (!hashTable[index].empty() && keys[index] == key) {
            value = hashTable[index];
            return true;
        }

        index = (index + 1) % TABLE_SIZE;
    }

    return false;
}

// Вывод таблицы
void vivod() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << i << ": ";

        if (hashTable[i].empty())
            cout << "пусто";
        else
            cout << "ключ = " << keys[i] << ", значение = " << hashTable[i];

        cout << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        // Задание 4: вывод пустой таблицы
        cout << "Пустая таблица:\n";
        vivod();

        cout << "\nДобавление элементов:\n";

        // Задание 2: добавляем 7-9 элементов
        insert(12, "fff");
        insert(3, "AAA");
        insert(23, "abc");
        insert(1, "sss");
        insert(2, "rrr");
        insert(10, "ttt");
        insert(18, "yyy");
        insert(26, "uuu");

        // Задание 3: добавляем элемент для коллизии
        insert(13, "BBB");

        cout << "\nТаблица после добавления:\n";
        vivod();

        // Задание 2: поиск с замером времени
        string value;
        int keySearch = 0000;

        auto start = high_resolution_clock::now();

        if (search1(keySearch, value)) {
            cout << "\nНайдено по ключу " << keySearch << ": " << value << endl;
        }
        else {
            throw runtime_error("Элемент с ключом " + to_string(keySearch) + " не найден");
        }

        auto end = high_resolution_clock::now();

        cout << "Время поиска: "
            << duration_cast<nanoseconds>(end - start).count()
            << " нс\n";

        // Задание 5: перезапись значения существующего ключа
        insert(1, "NEW_VALUE");

        cout << "\nПосле перезаписи ключа 1:\n";

        if (search1(1, value)) {
            cout << "Новое значение: " << value << endl;
        }
        else {
            throw runtime_error("Ошибка при поиске перезаписанного ключа 1");
        }

        cout << "\nИтоговая таблица:\n";
        vivod();

        // Пример искусственной ошибки для проверки записи в файл
       // insert(-5, "test");
       //insert(99, "");

    }
    catch (const exception& e) {
        ErrorHandler::handleError(e);
    }

    return 0;
}