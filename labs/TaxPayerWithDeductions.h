#ifndef TAXPAYER_WITH_DEDUCTIONS_H
#define TAXPAYER_WITH_DEDUCTIONS_H

#include "Taxpayer.h"

// LAB_4 Производный класс
// TaxPayerWithDeductions — налогоплательщик с налоговыми вычетами
// Добавляет возможность учитывать налоговые вычеты и рассчитывать сумму возврата налога

class TaxPayerWithDeductions : public TaxPayer {
private:
    static constexpr double defaultDeductionRate = 13.0;  // Ставка возврата по умолчанию
    static constexpr double minTaxRate     = 0.0;   // Минимальная допустимая ставка
    static constexpr double maxTaxRate     = 100.0; // Максимальная допустимая ставка
  

    double deductions_;      // Сумма налоговых вычетов (например, расходы на лечение, образование)
    double deductionRate_;   // Ставка возврата налога от вычетов

public:
    // Конструктор с параметрами
    // Вызывает конструктор базового класса через список инициализации
    TaxPayerWithDeductions(const char* const inn, int year, 
                           const double& deductionRate = defaultDeductionRate);
    
    // Конструктор копирования
    TaxPayerWithDeductions(const TaxPayerWithDeductions& other);
    
    // Оператор присваивания
    TaxPayerWithDeductions& operator=(const TaxPayerWithDeductions& other);
    
    // Виртуальный деструктор
    virtual ~TaxPayerWithDeductions();
    
    // Добавление налогового вычета
    void addDeduction(const double& amount);
    
    // Получение суммы вычетов
    double getDeductions() const;
    
    // Получение ставки возврата
    double getDeductionRate() const;
    
    // Расчет суммы возврата налога (налог, который можно вернуть с вычетов)
    double getTaxRefund() const;
    
    // Переопределенный виртуальный метод print()
    // Выводит дополнительную информацию о вычетах и возврате
    virtual void print() const override;
};

#endif