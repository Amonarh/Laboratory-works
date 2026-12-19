
#include <iostream>
#include <string>
#include <clocale>
using namespace std;

// Базовый класс
class Publication {
private:
    string title;
    float price;

public:
    void getdata() {
        cout << "Введите название: ";
        getline(cin >> ws, title);

        cout << "Введите цену: ";
        cin >> price;
    }

    void putdata() {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << endl;
    }
};

// Производный класс книги
class book : public Publication {
private:
    int pages;

public:
    void getdata() {
        Publication::getdata();

        cout << "Введите количество страниц: ";
        cin >> pages;
    }

    void putdata() {
        Publication::putdata();

        cout << "Количество страниц: " << pages << endl;
    }
};

// Производный класс аудиокниги
class type : public Publication {
private:
    float minutes;

public:
    void getdata() {
        Publication::getdata();

        cout << "Введите продолжительность записи (мин): ";
        cin >> minutes;
    }

    void putdata() {
        Publication::putdata();

        cout << "Продолжительность записи: "
            << minutes << " мин." << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    book b;
    type t;

    cout << "=== Ввод данных о книге ===" << endl;
    b.getdata();

    cout << "\n=== Ввод данных об аудиокниге ===" << endl;
    t.getdata();

    cout << "\n=== Информация о книге ===" << endl;
    b.putdata();

    cout << "\n=== Информация об аудиокниге ===" << endl;
    t.putdata();

    return 0;
}
