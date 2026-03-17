#include "Calculator.h"
#include <iostream>

int main() {
    setlocale(LC_ALL, "Ukrainian");

    std::cout << "=== Демонстрація створення окремого об'єкта Calculator ===\n";
    Calculator calc;
    calc.Read();
    calc.Display();

    std::cout << "\n--- Арифметичні операції ---\n";
    std::cout << "Додавання: " << calc.add().toString() << "\n";
    std::cout << "Віднімання: " << calc.subtract().toString() << "\n";
    std::cout << "Множення: " << calc.multiply().toString() << "\n";
    calc.compare();

    std::cout << "\n=== Демонстрація масиву об'єктів (Статичний масив) ===\n";
    Calculator arr[2];
    Calculator::Fraction f1, f2, f3, f4;

    // Ініціалізація дробів
    f1.Init(2, 5000); // 2.5000
    f2.Init(1, 2500); // 1.2500
    f3.Init(-3, 7500); // -3.7500
    f4.Init(0, 5000); // 0.5000

    arr[0].Init(f1, f2);
    arr[1].Init(f3, f4);

    for (int i = 0; i < 2; ++i) {
        std::cout << "\nКалькулятор " << i + 1 << ":\n";
        std::cout << arr[i].toString() << "\n";
        std::cout << "Додавання: " << arr[i].add().toString() << "\n";
    }

    std::cout << "\n=== Демонстрація динамічного створення ===\n";
    Calculator* dynCalc = new Calculator();
    Calculator::Fraction dynF1, dynF2;
    dynF1.Init(10, 0);
    dynF2.Init(5, 500);

    dynCalc->setOperand1(dynF1);
    dynCalc->setOperand2(dynF2);
    dynCalc->Display();

    delete dynCalc; // Звільнення пам'яті

    return 0;
}