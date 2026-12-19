
#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите размер массива n: ";
    cin >> n;

    // Выделение динамической памяти
    int* arr = new int[n];

    cout << "Введите " << n << " целых чисел:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Вывод содержимого массива
    cout << "\nСодержимое массива:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "arr[" << i << "] = " << arr[i] << endl;
    }

    // Адрес начала массива
    cout << "\nАдрес начала массива: "
        << static_cast<void*>(arr) << endl;

    // Адреса элементов и расстояния
    cout << "\nАдреса элементов и расстояние от начала массива:" << endl;

    for (int i = 0; i < n; i++) {
        cout << "Элемент arr[" << i << "]"
            << ", адрес: " << static_cast<void*>(&arr[i])
            << ", расстояние: "
            << (reinterpret_cast<char*>(&arr[i]) -
                reinterpret_cast<char*>(arr))
            << " байт" << endl;
    }

    // Освобождение памяти
    delete[] arr;
    cout << "\nПамять успешно освобождена." << endl;

    return 0;
}
