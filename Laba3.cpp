#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <iomanip>
#include <set>
#include <Windows.h>

// Ввод номера комнаты (только базовая валидация)
int inputRoomNumber() {
    int value;
    while (true) {
        std::cout << "Введите номер комнаты: ";
        std::cin >> value;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Пожалуйста, введите целое число.\n";
            continue;
        }

        if (std::cin.peek() != '\n') {
            std::cout << "Ошибка! Введите только целое число.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (value < 1 || value > 9999) {
            std::cout << "Ошибка! Номер комнаты должен быть от 1 до 9999.\n";
            continue;
        }

        return value;
    }
}

// === Ввод цены с отображением диапазона в приглашении ===
double inputPrice(const std::string& typeName, double min, double max) {
    std::string prompt = "Введите базовую стоимость " + typeName + " ("
        + std::to_string(static_cast<int>(min)) + "–"
        + std::to_string(static_cast<int>(max)) + "): ";
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Пожалуйста, введите число.\n";
            continue;
        }

        if (std::cin.peek() != '\n') {
            std::cout << "Ошибка! Введите только число.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (value < min || value > max) {
            std::cout << "Ошибка! Значение должно быть от "
                << static_cast<int>(min) << " до " << static_cast<int>(max) << ".\n";
            continue;
        }

        return value;
    }
}

// === Ввод скидки ===
double inputDiscount(double min, double max) {
    std::string prompt = "Введите процент скидки ("
        + std::to_string(static_cast<int>(min)) + "–"
        + std::to_string(static_cast<int>(max)) + "%): ";
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Пожалуйста, введите число.\n";
            continue;
        }

        if (std::cin.peek() != '\n') {
            std::cout << "Ошибка! Введите только число.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (value < min || value > max) {
            std::cout << "Ошибка! Значение должно быть от "
                << static_cast<int>(min) << " до " << static_cast<int>(max) << ".\n";
            continue;
        }

        return value;
    }
}

// === Универсальный ввод целого числа в заданном диапазоне ===
int inputIntInRange(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите целое число от " << min << " до " << max << ".\n";
            continue;
        }

        if (std::cin.peek() != '\n') {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите только число.\n";
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (value < min || value > max) {
            std::cout << "Ошибка! Значение должно быть от " << min << " до " << max << ".\n";
            continue;
        }

        return value;
    }
}

// === Strategy: расчёт цены ===
class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double applyDiscount(double basePrice) const = 0;
    virtual bool isNoDiscount() const { return false; }
};

class NoDiscount : public PricingStrategy {
public:
    double applyDiscount(double basePrice) const override { return basePrice; }
    bool isNoDiscount() const override { return true; }
};

class PercentageDiscount : public PricingStrategy {
private:
    double discountPercentage;
public:
    PercentageDiscount(double percentage) : discountPercentage(percentage) {}

    double applyDiscount(double basePrice) const override {
        return basePrice * (1.0 - discountPercentage / 100.0);
    }
};

// === Базовый класс номера ===
class Room {
protected:
    int roomNumber;
    double basePrice;
    std::unique_ptr<PricingStrategy> discountStrategy;

public:
    Room(int num, double base, std::unique_ptr<PricingStrategy> strategy)
        : roomNumber(num), basePrice(base), discountStrategy(std::move(strategy)) {
    }

    virtual ~Room() = default;

    virtual double calculatePrice() const {
        return discountStrategy->applyDiscount(basePrice);
    }

    virtual void displayInfo() const = 0;
    virtual std::string getRoomType() const = 0;

    bool hasNoDiscount() const {
        return discountStrategy->isNoDiscount();
    }

    int getRoomNumber() const { return roomNumber; }
};

class StandardRoom : public Room {
public:
    StandardRoom(int num, double base, std::unique_ptr<PricingStrategy> strategy)
        : Room(num, base, std::move(strategy)) {
    }

    void displayInfo() const override {
        std::cout << "Тип: Стандартный номер\n";
        std::cout << "Номер: " << roomNumber << "\n";
        std::cout << "Базовая стоимость: " << std::fixed << std::setprecision(2) << basePrice << " руб.\n";
        if (!hasNoDiscount()) {
            std::cout << "Стоимость со скидкой: " << std::fixed << std::setprecision(2) << calculatePrice() << " руб.\n";
        }
    }

    std::string getRoomType() const override { return "Стандартный"; }
};

class LuxuryRoom : public Room {
public:
    LuxuryRoom(int num, double base, std::unique_ptr<PricingStrategy> strategy)
        : Room(num, base, std::move(strategy)) {
    }

    void displayInfo() const override {
        std::cout << "Тип: Люкс номер\n";
        std::cout << "Номер: " << roomNumber << "\n";
        std::cout << "Базовая стоимость: " << std::fixed << std::setprecision(2) << basePrice << " руб.\n";
        if (!hasNoDiscount()) {
            std::cout << "Стоимость со скидкой: " << std::fixed << std::setprecision(2) << calculatePrice() << " руб.\n";
        }
    }

    std::string getRoomType() const override { return "Люкс"; }
};

// === Класс гостиницы ===
class Hotel {
private:
    std::vector<Room*> rooms;
    std::set<int> roomNumbers;

public:
    void addRoom(Room* room) {
        if (room) {
            roomNumbers.insert(room->getRoomNumber());
            rooms.push_back(room);
        }
    }

    bool isRoomNumberExists(int number) const {
        return roomNumbers.find(number) != roomNumbers.end();
    }

    void displayAllRooms() const {
        if (rooms.empty()) {
            std::cout << "В гостинице нет номеров.\n";
            return;
        }

        std::cout << "\n=== СПИСОК НОМЕРОВ ГОСТИНИЦЫ ===\n";
        for (size_t i = 0; i < rooms.size(); ++i) {
            std::cout << "\nНомер " << i + 1 << ":\n";
            rooms[i]->displayInfo();
            std::cout << "------------------------------\n";
        }
    }

    double calculateAveragePrice() const {
        if (rooms.empty()) {
            throw std::runtime_error("Невозможно рассчитать среднюю стоимость: в гостинице нет номеров");
        }

        double total = 0.0;
        for (const auto& room : rooms) {
            total += room->calculatePrice();
        }
        return total / rooms.size();
    }

    ~Hotel() {
        for (auto room : rooms) {
            delete room;
        }
    }
};

// === Меню ===
void display_menu() {
    std::cout << "\n=== СИСТЕМА УПРАВЛЕНИЯ ГОСТИНИЦЕЙ ===\n";
    std::cout << "1. Добавить стандартный номер\n";
    std::cout << "2. Добавить люкс номер\n";
    std::cout << "3. Показать все номера\n";
    std::cout << "4. Рассчитать среднюю стоимость номеров\n";
    std::cout << "5. Выход\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Hotel hotel;
    int choice;

    std::cout << "Добро пожаловать в систему управления гостиницей!\n";

    do {
        display_menu();
        choice = inputIntInRange("Выберите опцию: ", 1, 5);

        try {
            switch (choice) {
            case 1:
            case 2: {
                bool isLuxury = (choice == 2);

                std::cout << "\n=== ДОБАВЛЕНИЕ " << (isLuxury ? "ЛЮКСА" : "СТАНДАРТА") << " ===\n";

                // Ввод и проверка уникальности номера комнаты
                int roomNumber;
                while (true) {
                    roomNumber = inputRoomNumber();
                    if (hotel.isRoomNumberExists(roomNumber)) {
                        std::cout << "Ошибка! Номер комнаты " << roomNumber << " уже существует.\n";
                        continue;
                    }
                    break;
                }

                // Ввод цены с диапазоном
                double basePrice;
                if (isLuxury) {
                    basePrice = inputPrice("люкса", 5000.0, 15000.0);
                }
                else {
                    basePrice = inputPrice("стандарта", 100.0, 5000.0);
                }

                // Выбор типа скидки — чёткий диапазон 1–2
                int discountChoice = inputIntInRange(
                    "Выберите тип скидки:\n1. Без скидки\n2. Процентная скидка\nВаш выбор: ", 1, 2
                );

                std::unique_ptr<PricingStrategy> strategy;
                if (discountChoice == 1) {
                    strategy = std::make_unique<NoDiscount>();
                }
                else {
                    double minDiscount = 1.0;
                    double maxDiscount = isLuxury ? 50.0 : 100.0;
                    double discount = inputDiscount(minDiscount, maxDiscount);
                    strategy = std::make_unique<PercentageDiscount>(discount);
                }

                // Создание номера
                Room* room;
                if (isLuxury) {
                    room = new LuxuryRoom(roomNumber, basePrice, std::move(strategy));
                }
                else {
                    room = new StandardRoom(roomNumber, basePrice, std::move(strategy));
                }

                hotel.addRoom(room);
                std::cout << "\nНомер успешно добавлен!\n";
                break;
            }
            case 3:
                hotel.displayAllRooms();
                break;
            case 4: {
                double avg = hotel.calculateAveragePrice();
                std::cout << "\nСредняя стоимость номеров: "
                    << std::fixed << std::setprecision(2) << avg << " руб.\n";
                break;
            }
            case 5:
                std::cout << "Выход из системы...\n";
                break;
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        }

    } while (choice != 5);

    return 0;
}