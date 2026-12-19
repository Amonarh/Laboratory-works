
#include <deque>
#include <iostream>
#include <memory>
#include <random>
#include <utility>
#include <clocale>

class Base {
protected:
    int id;

public:
    explicit Base(int id) : id(id) {}

    virtual ~Base() {
        std::cout << "   ~Base " << id << '\n';
    }

    virtual void show() const {
        std::cout << "Объект " << id << ": тип Base\n";
    }
};

class Derived : public Base {
public:
    explicit Derived(int id) : Base(id) {}

    ~Derived() override {
        std::cout << " ~Derived " << id << '\n';
    }

    void show() const override {
        std::cout << "Объект " << id << ": тип Derived\n";
    }
};

using Storage = std::deque<std::unique_ptr<Base>>;

void add(Storage& storage, std::unique_ptr<Base> copy) {
    storage.push_back(std::move(copy));
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::mt19937 generator(std::random_device{}());
    std::bernoulli_distribution chooseDerived(0.5);

    Storage storage;

    std::cout << "Создание объектов (удаляются оригиналы):\n";

    for (int id = 0; id < 8; ++id) {
        if (chooseDerived(generator)) {
            Derived original(id);
            add(storage, std::make_unique<Derived>(original));
        }
        else {
            Base original(id);
            add(storage, std::make_unique<Base>(original));
        }
    }

    std::cout << "Объекты из хранилища:\n";

    for (const auto& object : storage) {
        object->show();
    }

    std::cout << "\nОсвобождение ресурсов:\n";

    while (!storage.empty()) {
        storage.pop_front();
    }
}
