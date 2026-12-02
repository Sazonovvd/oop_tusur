#include "Taxpayer.h"
#include <iostream>
#include <stdexcept>
#include <clocale> // Для setlocale

int main() {
    // Устанавливаем локаль для корректного вывода кириллицы в консоли
    setlocale(LC_ALL, "Russian");

    try {
        // ==========================================
        // LAB_2: Базовая работа
        // ==========================================
        std::cout << "=== 1. Информация о налогоплательщике (LAB_2) ===" << std::endl;
        TaxPayer payer("123456789012", 2023);
        
        // Добавление доходов
        payer.addIncome(50000.0, true);   // облагаемый
        payer.addIncome(10000.0, false);  // необлагаемый
        payer.print();

        // ==========================================
        // LAB_3: Перегрузка конструктора (частично рассчитанный доход)
        // ==========================================
        std::cout << "\n=== 2. Конструктор с частично рассчитанным доходом (LAB_3) ===" << std::endl;
        TaxPayer payer2("9876543210", 2024, 100000.0, 20000.0);
        payer2.print();

        // ==========================================
        // LAB_3: Добавление дохода ПОСЛЕ вычета налога
        // ==========================================
        std::cout << "\n=== 3. Добавление дохода ПОСЛЕ вычета налога (LAB_3) ===" << std::endl;
        // Допустим, человек получил на руки 87000 руб. При ставке 13% это значит, 
        // что "грязный" доход был 100000, а налог 13000.
        payer.addIncomeAfterTax(87000.0);
        std::cout << "После добавления 87000 руб. 'на руки':" << std::endl;
        payer.print();

        // ==========================================
        // LAB_3: Проверка оператора >>
        // ==========================================
        std::cout << "\n=== 4. Проверка оператора >> (LAB_3) ===" << std::endl;
        TaxPayer payer3("112233445566", 2023);
        std::cout << "Введите сумму дохода 'на руки' (например, 43500) и нажмите Enter: ";
        std::cin >> payer3; // Вызовет operator>>, который внутри вызовет addIncomeAfterTax
        std::cout << "Результат после ввода через cin >>:" << std::endl;
        payer3.print();

        // ==========================================
        // LAB_3: Проверка оператора += для суммирования налогов
        // ==========================================
        std::cout << "\n=== 5. Проверка оператора += для суммирования налогов (LAB_3) ===" << std::endl;
        double totalTaxesAllPayers = 0.0;
        totalTaxesAllPayers += payer;
        totalTaxesAllPayers += payer2;
        totalTaxesAllPayers += payer3;
        std::cout << "Суммарный налог, уплаченный всеми налогоплательщиками: " 
                  << totalTaxesAllPayers << " руб." << std::endl;

        // ==========================================
        // LAB_2: Демонстрация исключительных ситуаций (минимум 6)
        // ==========================================
        std::cout << "\n=== 6. Проверка исключительных ситуаций ===" << std::endl;

        // 1. Пустой ИНН
        try {
            TaxPayer invalid("", 2023);
        } catch (const std::exception& e) {
            std::cout << "1. Ошибка: " << e.what() << std::endl;
        }

        // 2. Неверная длина ИНН
        try {
            TaxPayer invalid("12345", 2023);
        } catch (const std::exception& e) {
            std::cout << "2. Ошибка: " << e.what() << std::endl;
        }

        // 3. ИНН содержит нецифровые символы
        try {
            TaxPayer invalid("12345abcde", 2023);
        } catch (const std::exception& e) {
            std::cout << "3. Ошибка: " << e.what() << std::endl;
        }

        // 4. Недопустимый год
        try {
            TaxPayer invalid("123456789012", 1800);
        } catch (const std::exception& e) {
            std::cout << "4. Ошибка: " << e.what() << std::endl;
        }

        // 5. Отрицательный доход
        try {
            payer.addIncome(-100.0, true);
        } catch (const std::exception& e) {
            std::cout << "5. Ошибка: " << e.what() << std::endl;
        }

        // 6. Недопустимый процент налога
        try {
            payer.setTaxRate(150.0);
        } catch (const std::exception& e) {
            std::cout << "6. Ошибка: " << e.what() << std::endl;
        }
        
        // 7. Отрицательный доход "на руки"
        try {
            payer.addIncomeAfterTax(-500.0);
        } catch (const std::exception& e) {
            std::cout << "7. Ошибка: " << e.what() << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "Непредвиденная ошибка в LAB_2 LAB_3: " << e.what() << std::endl;
        return 1;
    }
    try {
        // ==========================================
        // LAB_4 Наследование и полиморфизм
        // ==========================================

        std::cout << std::endl << "════════════════════════════════════════════════════════════╗" << std::endl;
        std::cout << "LAB_4: Наследование и полиморфизм" << std::endl;
        std::cout << "════════════════════════════════════════════════════════════╝" << std::endl;
        
        // ═══ Тест 1: Создание объекта производного класса ═══
        std::cout << "\n=== 4.1. Создание объекта производного класса ===" << std::endl;
        TaxPayerWithDeductions payerWithDeductions("555666777888", 2023, 13.0);
        payerWithDeductions.addIncome(100000.0, true);      // Налогооблагаемый доход
        payerWithDeductions.addDeduction(50000.0);          // Вычет на лечение
        payerWithDeductions.addDeduction(30000.0);          // Вычет на образование
        payerWithDeductions.print();
        // Ожидается: доход 100000, налог 13000, вычеты 80000, возврат 10400
        
        // ═══ Тест 2: Полиморфизм через указатели на базовый класс ═══
        std::cout << "\n=== 4.2. Полиморфизм через указатели на базовый класс ===" << std::endl;
        
        // Создаем массив указателей на базовый класс
        TaxPayer* taxpayers[3];
        taxpayers[0] = new TaxPayer("111111111111", 2023);
        taxpayers[0]->addIncome(80000.0, true);
        
        taxpayers[1] = new TaxPayerWithDeductions("222222222222", 2023, 13.0);
        taxpayers[1]->addIncome(120000.0, true);
        dynamic_cast<TaxPayerWithDeductions*>(taxpayers[1])->addDeduction(40000.0);
        
        taxpayers[2] = new TaxPayerWithDeductions("333333333333", 2024, 15.0);
        taxpayers[2]->addIncome(90000.0, true);
        dynamic_cast<TaxPayerWithDeductions*>(taxpayers[2])->addDeduction(60000.0);
        
        // Вызываем print() через указатели на базовый класс
        for (int i = 0; i < 3; ++i) {
            std::cout << "\n--- Налогоплательщик #" << (i + 1) << " ---" << std::endl;
            taxpayers[i]->print();  // ← Полиморфный вызов
        }
        
        // Освобождение памяти (благодаря виртуальному деструктору вызывается правильный деструктор)
        for (int i = 0; i < 3; ++i) {
            delete taxpayers[i];
        }
        
        // ═══ Тест 3: Демонстрация исключений в производном классе ═══
        std::cout << "\n=== 4.3. Проверка исключений в производном классе ===" << std::endl;
        
        try {
            TaxPayerWithDeductions invalid("444444444444", 2023, 150.0);  // Недопустимая ставка
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
        
        try {
            TaxPayerWithDeductions test("555555555555", 2023);
            test.addDeduction(-1000.0);  // Отрицательный вычет
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Непредвиденная ошибка в LAB_4: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}