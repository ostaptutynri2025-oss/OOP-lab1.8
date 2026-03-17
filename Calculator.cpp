#include "Calculator.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <iomanip>

const unsigned short MAX_FRACTION = 10000;

// ==========================================
// Реалізація методів Calculator::Fraction
// ==========================================

double Calculator::Fraction::toDouble() const {
    double val = std::abs(integerPart) + fractionalPart / (double)MAX_FRACTION;
    return (integerPart < 0) ? -val : val;
}

Calculator::Fraction Calculator::Fraction::fromDouble(double val) {
    Fraction f;
    f.integerPart = static_cast<long>(val);
    // Беремо дробову частину, переводимо в додатне число і множимо на 10000
    double frac = std::abs(val - f.integerPart);
    f.fractionalPart = static_cast<unsigned short>(std::round(frac * MAX_FRACTION));

    // Корекція округлення
    if (f.fractionalPart >= MAX_FRACTION) {
        f.integerPart += (val < 0) ? -1 : 1;
        f.fractionalPart -= MAX_FRACTION;
    }
    return f;
}

bool Calculator::Fraction::Init(long ip, unsigned short fp) {
    if (fp >= MAX_FRACTION) {
        std::cerr << "Помилка: дробова частина має бути меншою за " << MAX_FRACTION << "\n";
        return false;
    }
    integerPart = ip;
    fractionalPart = fp;
    return true;
}

void Calculator::Fraction::Read() {
    long ip;
    unsigned short fp;
    do {
        std::cout << "Введіть цілу частину (long): ";
        std::cin >> ip;
        std::cout << "Введіть дробову частину (0 - 9999): ";
        std::cin >> fp;
    } while (!Init(ip, fp));
}

void Calculator::Fraction::Display() const {
    std::cout << toString() << std::endl;
}

std::string Calculator::Fraction::toString() const {
    std::ostringstream oss;
    if (integerPart == 0 && toDouble() < 0) oss << "-"; // Обробка випадку -0.xxxx
    oss << integerPart << "." << std::setfill('0') << std::setw(4) << fractionalPart;
    return oss.str();
}

long Calculator::Fraction::getIntegerPart() const { return integerPart; }
unsigned short Calculator::Fraction::getFractionalPart() const { return fractionalPart; }

bool Calculator::Fraction::setIntegerPart(long ip) {
    integerPart = ip;
    return true;
}

bool Calculator::Fraction::setFractionalPart(unsigned short fp) {
    if (fp < MAX_FRACTION) {
        fractionalPart = fp;
        return true;
    }
    return false;
}

// Перевантаження арифметичних операторів
Calculator::Fraction Calculator::Fraction::operator+(const Fraction& other) const {
    return fromDouble(this->toDouble() + other.toDouble());
}

Calculator::Fraction Calculator::Fraction::operator-(const Fraction& other) const {
    return fromDouble(this->toDouble() - other.toDouble());
}

Calculator::Fraction Calculator::Fraction::operator*(const Fraction& other) const {
    return fromDouble(this->toDouble() * other.toDouble());
}

// Перевантаження операторів порівняння
bool Calculator::Fraction::operator==(const Fraction& other) const {
    return this->integerPart == other.integerPart && this->fractionalPart == other.fractionalPart;
}
bool Calculator::Fraction::operator!=(const Fraction& other) const { return !(*this == other); }
bool Calculator::Fraction::operator>(const Fraction& other) const { return this->toDouble() > other.toDouble(); }
bool Calculator::Fraction::operator<(const Fraction& other) const { return this->toDouble() < other.toDouble(); }
bool Calculator::Fraction::operator>=(const Fraction& other) const { return !(*this < other); }
bool Calculator::Fraction::operator<=(const Fraction& other) const { return !(*this > other); }

// ==========================================
// Реалізація методів Calculator
// ==========================================

bool Calculator::Init(const Fraction& op1, const Fraction& op2) {
    operand1 = op1;
    operand2 = op2;
    return true;
}

void Calculator::Read() {
    std::cout << "--- Введення першого операнда ---\n";
    operand1.Read();
    std::cout << "--- Введення другого операнда ---\n";
    operand2.Read();
}

void Calculator::Display() const {
    std::cout << "Калькулятор: Операнд1 = " << operand1.toString()
        << ", Операнд2 = " << operand2.toString() << "\n";
}

std::string Calculator::toString() const {
    return "Calc[" + operand1.toString() + ", " + operand2.toString() + "]";
}

Calculator::Fraction Calculator::getOperand1() const { return operand1; }
Calculator::Fraction Calculator::getOperand2() const { return operand2; }

bool Calculator::setOperand1(const Fraction& op) { operand1 = op; return true; }
bool Calculator::setOperand2(const Fraction& op) { operand2 = op; return true; }

Calculator::Fraction Calculator::add() const { return operand1 + operand2; }
Calculator::Fraction Calculator::subtract() const { return operand1 - operand2; }
Calculator::Fraction Calculator::multiply() const { return operand1 * operand2; }

void Calculator::compare() const {
    std::cout << "Результати порівняння:\n";
    if (operand1 == operand2) std::cout << operand1.toString() << " == " << operand2.toString() << "\n";
    if (operand1 != operand2) std::cout << operand1.toString() << " != " << operand2.toString() << "\n";
    if (operand1 > operand2)  std::cout << operand1.toString() << " > " << operand2.toString() << "\n";
    if (operand1 < operand2)  std::cout << operand1.toString() << " < " << operand2.toString() << "\n";
}