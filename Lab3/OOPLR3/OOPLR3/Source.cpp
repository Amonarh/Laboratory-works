
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <clocale>

class Detail;
using Store = std::vector<std::unique_ptr<Detail>>;

class Detail {
    std::string name;
    double mass;

protected:
    Detail(const std::string& name, double mass)
        : name(name), mass(mass) {
    }

    Detail(const Detail&) = default;

    virtual const char* kind() const {
        return "Деталь";
    }

    template <class T>
    friend void addPart(Store&, const std::string&, double);

public:
    virtual ~Detail() {
        std::cout << "Удалено: " << name << '\n';
    }

    void print() const {
        std::cout << kind() << ": " << name
            << ", масса: " << mass << " кг\n";
    }
};

class Assembly : public Detail {
protected:
    Assembly(const std::string& name, double mass)
        : Detail(name, mass) {
    }

    Assembly(const Assembly&) = default;

    const char* kind() const override {
        return "Сборка";
    }

    template <class T>
    friend void addPart(Store&, const std::string&, double);
};

template <class T>
void addPart(Store& store, const std::string& name, double mass) {
    store.push_back(std::unique_ptr<Detail>(new T(name, mass)));
}

int main() {
    setlocale(LC_ALL, "Russian");

    Store parts;

    addPart<Detail>(parts, "Болт", 0.05);
    addPart<Detail>(parts, "Гайка", 0.02);
    addPart<Assembly>(parts, "Редуктор", 12.5);
    addPart<Detail>(parts, "Вал", 3.2);
    addPart<Assembly>(parts, "Коробка передач", 45.0);

    std::cout << "Содержимое хранилища:\n";

    for (const auto& part : parts) {
        part->print();
    }

    std::cout << "\nОсвобождение памяти:\n";

    for (auto& part : parts) {
        part.reset();
    }
}
