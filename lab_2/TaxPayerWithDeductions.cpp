#include "TaxPayerWithDeductions.h"
#include <stdexcept>
#include <string>

// LAB_4 Реализация производного класса

// Конструктор с параметрами
TaxPayerWithDeductions::TaxPayerWithDeductions(const char* const inn, int year, 
                                               const double& deductionRate)
    : TaxPayer(inn, year),           // Вызов конструктора базового класса
      deductions_(minTaxRate),
      deductionRate_(deductionRate)
{
    if (deductionRate < minTaxRate || deductionRate > maxTaxRate) {
        throw std::invalid_argument("Ставка возврата налога должна быть от 0 до 100%");
    }
}

// Конструктор копирования
TaxPayerWithDeductions::TaxPayerWithDeductions(const TaxPayerWithDeductions& other)
    : TaxPayer(other),               // Вызов конструктора копирования базового класса
      deductions_(other.deductions_),
      deductionRate_(other.deductionRate_)
{
}

// Оператор присваивания
TaxPayerWithDeductions& TaxPayerWithDeductions::operator=(const TaxPayerWithDeductions& other) {
    if (this != &other) {
        TaxPayer::operator=(other);  // Вызов оператора присваивания базового класса
        deductions_ = other.deductions_;
        deductionRate_ = other.deductionRate_;
    }
    return *this;
}

// Виртуальный деструктор
TaxPayerWithDeductions::~TaxPayerWithDeductions() {
    // Деструктор базового класса вызывается автоматически
}

// Добавление налогового вычета
void TaxPayerWithDeductions::addDeduction(const double& amount) {
    if (amount <= minTaxRate) {
        throw std::invalid_argument("Сумма вычета должна быть положительной");
    }
    deductions_ += amount;
}

// Получение суммы вычетов
double TaxPayerWithDeductions::getDeductions() const {
    return deductions_;
}

// Получение ставки возврата
double TaxPayerWithDeductions::getDeductionRate() const {
    return deductionRate_;
}

// Расчет суммы возврата налога
double TaxPayerWithDeductions::getTaxRefund() const {
    return deductions_ * (deductionRate_ / maxTaxRate);
}

// Переопределенный метод print()
// Сначала вызывает print() базового класса, затем добавляет информацию о вычетах
void TaxPayerWithDeductions::print() const {
    TaxPayer::print();  // Вызов метода базового класса
    
    std::cout << "--- Налоговые вычеты (Лаба 4) ---" << std::endl;
    std::cout << "Сумма налоговых вычетов: " << deductions_ << " руб." << std::endl;
    std::cout << "Ставка возврата налога: " << deductionRate_ << "%" << std::endl;
    std::cout << "Сумма возврата налога: " << getTaxRefund() << " руб." << std::endl;
}