
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <clocale>
using namespace std;

// Перечисление типов книг
enum class BookType {
    Fiction = 1,
    Technical = 2
};

// Класс книги
class Book {
private:
    string author;
    string title;
    BookType type;

public:
    // Пользовательский конструктор с тремя параметрами
    Book(const string& a, const string& t, BookType tp) {
        if (a.empty() || a.find_first_not_of(" \t\n\r") == string::npos ||
            t.empty() || t.find_first_not_of(" \t\n\r") == string::npos) {
            throw invalid_argument(
                "Ошибка: автор и название книги не могут быть пустыми!");
        }

        author = a;
        title = t;
        type = tp;
    }

    string getAuthor() const { return author; }
    string getTitle() const { return title; }
    BookType getType() const { return type; }

    void printInfo() const {
        cout << "Автор: " << author << endl;
        cout << "Название: " << title << endl;
        cout << "Тип: " << (type == BookType::Fiction ?
            "художественная" : "техническая") << endl;
        cout << "------------------------" << endl;
    }
};

// Класс библиотеки
class Library {
private:
    vector<Book> books;

public:
    void addBook(const string& author, const string& title, BookType type) {
        books.emplace_back(author, title, type);
    }

    void showAll() const {
        cout << "=== Список книг в библиотеке ===" << endl;
        for (const auto& book : books) {
            book.printInfo();
        }
    }

    // Подсчёт с использованием switch
    void countWithSwitch() const {
        int fictionCount = 0;
        int technicalCount = 0;

        for (const auto& book : books) {
            switch (book.getType()) {
            case BookType::Fiction:
                fictionCount++;
                break;
            case BookType::Technical:
                technicalCount++;
                break;
            }
        }

        cout << "\n=== Подсчёт с помощью switch ===" << endl;
        cout << "Художественных книг: " << fictionCount << endl;
        cout << "Технических книг: " << technicalCount << endl;
    }

    // Подсчёт без switch
    void countWithoutSwitch() const {
        int fictionCount = 0;
        int technicalCount = 0;

        for (const auto& book : books) {
            if (book.getType() == BookType::Fiction)
                fictionCount++;
            else if (book.getType() == BookType::Technical)
                technicalCount++;
        }

        cout << "\n=== Подсчёт без switch ===" << endl;
        cout << "Художественных книг: " << fictionCount << endl;
        cout << "Технических книг: " << technicalCount << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        Library lib;

        lib.addBook("А.С. Пушкин", "Евгений Онегин", BookType::Fiction);
        lib.addBook("Л.Н. Толстой", "Анна Каренина", BookType::Fiction);
        lib.addBook("Ф.М. Достоевский", "Идиот", BookType::Fiction);
        lib.addBook("Б. Страуструп", "Язык программирования C++", BookType::Technical);
        lib.addBook("Д. Кнут", "Искусство программирования", BookType::Technical);
        lib.addBook("Э. Таненбаум", "Компьютерные сети", BookType::Technical);

        lib.showAll();
        lib.countWithSwitch();
        lib.countWithoutSwitch();
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}
