#pragma once
#include <string>

class Calculator {
public:
    // Вкладений клас Fraction
    class Fraction {
    private:
        long integerPart;
        unsigned short fractionalPart; // Зберігаємо до 4 знаків (від 0 до 9999)

        // Допоміжні методи для спрощення арифметики
        double toDouble() const;
        static Fraction fromDouble(double val);

    public:
        // Обов'язкові методи
        bool Init(long ip, unsigned short fp);
        void Read();
        void Display() const;
        std::string toString() const;

        // Методи доступу
        long getIntegerPart() const;
        unsigned short getFractionalPart() const;
        bool setIntegerPart(long ip);
        bool setFractionalPart(unsigned short fp); // Перевірка на коректність (< 10000)

        // Арифметичні операції
        Fraction operator+(const Fraction& other) const;
        Fraction operator-(const Fraction& other) const;
        Fraction operator*(const Fraction& other) const;

        // Операції порівняння
        bool operator==(const Fraction& other) const;
        bool operator!=(const Fraction& other) const;
        bool operator>(const Fraction& other) const;
        bool operator<(const Fraction& other) const;
        bool operator>=(const Fraction& other) const;
        bool operator<=(const Fraction& other) const;
    };

private:
    Fraction operand1;
    Fraction operand2;

public:
    // Обов'язкові методи калькулятора
    bool Init(const Fraction& op1, const Fraction& op2);
    void Read();
    void Display() const;
    std::string toString() const;

    // Методи доступу
    Fraction getOperand1() const;
    Fraction getOperand2() const;
    bool setOperand1(const Fraction& op);
    bool setOperand2(const Fraction& op);

    // Операції калькулятора (делегують роботу вкладеному класу)
    Fraction add() const;
    Fraction subtract() const;
    Fraction multiply() const;
    void compare() const;
}; 