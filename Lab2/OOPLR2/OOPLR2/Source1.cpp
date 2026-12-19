
#include <iostream>
#include <string>
#include <clocale>
using namespace std;

// Базовый класс издания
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

// Базовый класс продаж
class sales {
private:
    float salesArray[3];

public:
    void getdata() {
        cout << "Введите стоимость продаж за 3 месяца:" << endl;

        for (int i = 0; i < 3; i++) {
            cout << "Месяц " << i + 1 << ": ";
            cin >> salesArray[i];
        }
    }

    void putdata() {
        cout << "Продажи за последние 3 месяца:" << endl;

        for (int i = 0; i < 3; i++) {
            cout << "Месяц " << i + 1 << ": "
                << salesArray[i] << endl;
        }
    }
};

// Класс книги с множественным наследованием
class book : public Publication, public sales {
private:
    int pages;

public:
    void getdata() {
        Publication::getdata();

        cout << "Введите количество страниц: ";
        cin >> pages;

        sales::getdata();
    }

    void putdata() {
        Publication::putdata();

        cout << "Количество страниц: " << pages << endl;

        sales::putdata();
    }
};

// Класс аудиокниги с множественным наследованием
class type : public Publication, public sales {
private:
    float minutes;

public:
    void getdata() {
        Publication::getdata();

        cout << "Введите продолжительность записи (мин): ";
        cin >> minutes;

        sales::getdata();
    }

    void putdata() {
        Publication::putdata();

        cout << "Продолжительность записи: "
            << minutes << " мин." << endl;

        sales::putdata();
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
