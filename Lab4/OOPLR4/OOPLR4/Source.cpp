
#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>
#include <new>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

class ProgramError {
protected:
    string message;

public:
    ProgramError(string m = "Ошибка в программе") {
        message = m;
    }

    virtual ~ProgramError() {}

    virtual string type() const {
        return "Ошибка в программе";
    }

    void print() const {
        cout << "[" << type() << "] " << message << endl;
    }
};

class InsufficientMemoryError : public ProgramError {
public:
    InsufficientMemoryError(string m = "Недостаточно памяти")
        : ProgramError(m) {
    }

    string type() const override {
        return "Недостаточно памяти";
    }
};

class IOError : public ProgramError {
public:
    IOError(string m = "Ошибка ввода/вывода")
        : ProgramError(m) {
    }

    string type() const override {
        return "Ошибка ввода/вывода";
    }
};

class FileReadError : public IOError {
public:
    FileReadError(string m = "Ошибка чтения файла")
        : IOError(m) {
    }

    string type() const override {
        return "Ошибка чтения файла";
    }
};

class FileWriteError : public IOError {
public:
    FileWriteError(string m = "Ошибка записи файла")
        : IOError(m) {
    }

    string type() const override {
        return "Ошибка записи файла";
    }
};

class OverflowError : public ProgramError {
public:
    OverflowError(string m = "Переполнение")
        : ProgramError(m) {
    }

    string type() const override {
        return "Переполнение";
    }
};

template <class T>
class PtrArray {
private:
    T** data;
    int count;
    int capacity;

    PtrArray(const PtrArray&) = delete;
    PtrArray& operator=(const PtrArray&) = delete;

public:
    PtrArray(int cap) {
        if (cap <= 0) {
            throw invalid_argument(
                "размер массива должен быть положительным, получено: "
                + to_string(cap));
        }

        capacity = cap;
        count = 0;
        data = new T * [capacity];
    }

    ~PtrArray() {
        for (int i = 0; i < count; i++) {
            delete data[i];
        }

        delete[] data;
    }

    // Метод принимает владение объектом.
    // Переданный указатель будет удалён при
    // переполнении массива или в деструкторе.
    void add(T* obj) {
        if (obj == nullptr) {
            throw invalid_argument(
                "нельзя добавить нулевой указатель");
        }

        if (count >= capacity) {
            delete obj;
            throw OverflowError(
                "массив заполнен, размер: "
                + to_string(capacity));
        }

        data[count] = obj;
        count++;
    }

    int size() const {
        return count;
    }

    T& operator[](int index) {
        if (index < 0 || index >= count) {
            throw out_of_range(
                "индекс " + to_string(index)
                + " вне диапазона [0, "
                + to_string(count) + ")");
        }

        return *data[index];
    }
};

int readFile(const string& name) {
    if (name.empty()) {
        throw FileReadError("пустое имя файла");
    }

    ifstream file(name);

    if (!file.is_open()) {
        throw FileReadError(
            "не удалось открыть файл: " + name);
    }

    int value;

    if (!(file >> value)) {
        throw FileReadError(
            "не удалось прочитать данные из файла: " + name);
    }

    return value;
}

void writeFile(const string& name, int data) {
    if (name.empty()) {
        throw FileWriteError("пустое имя файла для записи");
    }

    ofstream file(name);

    if (!file.is_open()) {
        throw FileWriteError(
            "не удалось открыть файл для записи: " + name);
    }

    if (!(file << data)) {
        throw FileWriteError("ошибка записи в файл: " + name);
    }

    cout << "Записано " << data << " в " << name << endl;
}

char* allocate(size_t size) {
    if (size > 1000000000ULL) {
        throw InsufficientMemoryError(
            "запрошено слишком много памяти: "
            + to_string(size));
    }

    try {
        return new char[size];
    }
    catch (const bad_alloc&) {
        throw InsufficientMemoryError(
            "не удалось выделить память");
    }
}

void demo() {
    cout << "1. PtrArray<ProgramError>" << endl;

    PtrArray<ProgramError> errors(5);

    errors.add(new ProgramError("общая ошибка"));
    errors.add(new InsufficientMemoryError());
    errors.add(new IOError());
    errors.add(new FileReadError());
    errors.add(new FileWriteError());

    for (int i = 0; i < errors.size(); i++) {
        errors[i].print();
    }

    cout << endl << "2. PtrArray<string>" << endl;

    PtrArray<string> words(3);

    words.add(new string("Привет"));
    words.add(new string("шаблонный"));
    words.add(new string("класс"));

    words[1] = "хороший";

    for (int i = 0; i < words.size(); i++) {
        cout << words[i] << " ";
    }

    cout << endl;

    cout << endl << "3. PtrArray<int>" << endl;

    PtrArray<int> numbers(3);

    numbers.add(new int(10));
    numbers.add(new int(20));
    numbers.add(new int(30));

    for (int i = 0; i < numbers.size(); i++) {
        cout << numbers[i] << " ";
    }

    cout << endl;

    cout << endl << "4. Исключения шаблонного класса" << endl;

    try {
        cout << errors[10].type() << endl;
    }
    catch (const out_of_range& e) {
        cout << "out_of_range: " << e.what() << endl;
    }

    try {
        cout << numbers[-1] << endl;
    }
    catch (const out_of_range& e) {
        cout << "out_of_range: " << e.what() << endl;
    }

    try {
        numbers.add(new int(40));
    }
    catch (const OverflowError& e) {
        e.print();
    }

    cout << endl << "5. invalid_argument" << endl;

    try {
        PtrArray<int> bad(-5);
    }
    catch (const invalid_argument& e) {
        cout << "invalid_argument: " << e.what() << endl;
    }

    try {
        words.add(nullptr);
    }
    catch (const invalid_argument& e) {
        cout << "invalid_argument: " << e.what() << endl;
    }

    cout << endl << "6. Иерархия ошибок в try/catch" << endl;

    // Создаём тестовый файл
    {
        ofstream prep("ok.txt");
        prep << 42;
    }

    try {
        cout << "readFile(ok.txt) = "
            << readFile("ok.txt") << endl;

        cout << readFile("missing.txt") << endl;
    }
    catch (const FileReadError& e) {
        e.print();
    }

    try {
        writeFile("out.txt", 100);
        writeFile("", 10);
    }
    catch (const FileWriteError& e) {
        e.print();
    }

    try {
        char* mem = allocate(100);

        cout << "Успешно выделено 100 байт" << endl;

        delete[] mem;

        allocate(2000000000ULL);
    }
    catch (const InsufficientMemoryError& e) {
        e.print();
    }

    try {
        throw IOError("сбой устройства");
    }
    catch (const ProgramError& e) {
        e.print();
    }

    cout << endl
        << "Выход из demo(): массивы удаляют свои объекты"
        << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    demo();

    return 0;
}

