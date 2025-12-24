#include "calculator.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef M_E
#define M_E 2.71828182845904523536
#endif

/**
 * @brief Инициализация калькулятора
 */
void calculator_init(Calculator *calc) {
    calc->display_value = 0.0;
    calc->memory_value = 0.0;
    calc->operand1 = 0.0;
    calc->operand2 = 0.0;
    calc->operation = '\0';
    calc->prev_operation = '\0';
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
    calc->error = false;
    strcpy(calc->error_message, "");
}

/**
 * @brief Добавление цифры
 */
void calculator_digit(Calculator *calc, int digit) {
    if (calc->error) {
        calculator_clear(calc);
    }
    
    if (calc->is_new_input) {
        calc->display_value = digit;
        calc->is_new_input = false;
        calc->has_decimal = false;
        calc->decimal_places = 0;
    } else {
        if (calc->has_decimal) {
            calc->decimal_places++;
            calc->display_value = calc->display_value + digit / pow(10, calc->decimal_places);
        } else {
            calc->display_value = calc->display_value * 10 + digit;
        }
    }
}

/**
 * @brief Добавление десятичной точки
 */
void calculator_decimal(Calculator *calc) {
    if (calc->error) {
        calculator_clear(calc);
    }
    
    if (calc->is_new_input) {
        calc->display_value = 0.0;
        calc->is_new_input = false;
    }
    
    if (!calc->has_decimal) {
        calc->has_decimal = true;
        calc->decimal_places = 0;
    }
}

/**
 * @brief Выполнение операции
 */
static void perform_operation(Calculator *calc) {
    if (calc->operation == '\0') {
        return;
    }
    
    calc->operand2 = calc->display_value;
    
    switch (calc->operation) {
        case '+':
            calc->operand1 = calc->operand1 + calc->operand2;
            break;
        case '-':
            calc->operand1 = calc->operand1 - calc->operand2;
            break;
        case '*':
            calc->operand1 = calc->operand1 * calc->operand2;
            break;
        case '/':
            if (calc->operand2 == 0.0) {
                calc->error = true;
                strcpy(calc->error_message, "Деление на ноль");
                return;
            }
            calc->operand1 = calc->operand1 / calc->operand2;
            break;
        case '^':
            calc->operand1 = pow(calc->operand1, calc->operand2);
            if (isnan(calc->operand1) || isinf(calc->operand1)) {
                calc->error = true;
                strcpy(calc->error_message, "Ошибка вычисления");
                return;
            }
            break;
        default:
            break;
    }
    
    calc->display_value = calc->operand1;
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Установка операции
 */
void calculator_operation(Calculator *calc, char operation) {
    if (calc->error) {
        calculator_clear(calc);
    }
    
    if (calc->operation != '\0' && !calc->is_new_input) {
        perform_operation(calc);
    } else {
        calc->operand1 = calc->display_value;
    }
    
    calc->operation = operation;
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Выполнение вычисления
 */
void calculator_equals(Calculator *calc) {
    if (calc->error) {
        calculator_clear(calc);
        return;
    }
    
    if (calc->operation != '\0') {
        perform_operation(calc);
        calc->operation = '\0';
    }
}

/**
 * @brief Полная очистка калькулятора
 */
void calculator_clear(Calculator *calc) {
    calc->display_value = 0.0;
    calc->operand1 = 0.0;
    calc->operand2 = 0.0;
    calc->operation = '\0';
    calc->prev_operation = '\0';
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
    calc->error = false;
    strcpy(calc->error_message, "");
}

/**
 * @brief Очистка текущего ввода
 */
void calculator_clear_entry(Calculator *calc) {
    calc->display_value = 0.0;
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Удаление последнего символа
 */
void calculator_backspace(Calculator *calc) {
    if (calc->error) {
        calculator_clear(calc);
        return;
    }
    
    if (!calc->is_new_input) {
        if (calc->has_decimal && calc->decimal_places > 0) {
            calc->decimal_places--;
            double factor = pow(10, calc->decimal_places);
            calc->display_value = floor(calc->display_value * factor) / factor;
            if (calc->decimal_places == 0) {
                calc->has_decimal = false;
            }
        } else {
            calc->display_value = floor(calc->display_value / 10);
            if (calc->display_value == 0) {
                calc->is_new_input = true;
            }
        }
    }
}

/**
 * @brief Вычисление квадратного корня
 */
void calculator_sqrt(Calculator *calc) {
    if (calc->error) {
        calculator_clear(calc);
    }
    
    if (calc->display_value < 0) {
        calc->error = true;
        strcpy(calc->error_message, "Корень из отрицательного числа");
        calc->display_value = 0;
        return;
    }
    
    calc->display_value = sqrt(calc->display_value);
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Вычисление процента
 */
void calculator_percent(Calculator *calc) {
    if (calc->error) {
        calculator_clear(calc);
    }
    
    if (calc->operation == '+' || calc->operation == '-') {
        calc->display_value = calc->operand1 * calc->display_value / 100.0;
    } else if (calc->operation == '*' || calc->operation == '/') {
        calc->display_value = calc->display_value / 100.0;
    } else {
        calc->display_value = calc->display_value / 100.0;
    }
    
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Вычисление обратного значения
 */
void calculator_inverse(Calculator *calc) {
    if (calc->error) {
        calculator_clear(calc);
    }
    
    if (calc->display_value == 0.0) {
        calc->error = true;
        strcpy(calc->error_message, "Деление на ноль");
        calc->display_value = 0;
        return;
    }
    
    calc->display_value = 1.0 / calc->display_value;
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Возведение в степень
 */
void calculator_power(Calculator *calc, double exponent) {
    if (calc->error) {
        calculator_clear(calc);
    }
    
    double result = pow(calc->display_value, exponent);
    if (isnan(result) || isinf(result)) {
        calc->error = true;
        strcpy(calc->error_message, "Ошибка вычисления");
        calc->display_value = 0;
        return;
    }
    
    calc->display_value = result;
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Вычисление факториала
 */
void calculator_factorial(Calculator *calc) {
    if (calc->error) {
        calculator_clear(calc);
    }
    
    if (calc->display_value < 0 || calc->display_value != floor(calc->display_value)) {
        calc->error = true;
        strcpy(calc->error_message, "Факториал только для целых неотрицательных чисел");
        calc->display_value = 0;
        return;
    }
    
    if (calc->display_value > 170) {
        calc->error = true;
        strcpy(calc->error_message, "Переполнение");
        calc->display_value = 0;
        return;
    }
    
    double result = 1.0;
    int n = (int)calc->display_value;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    
    calc->display_value = result;
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Сохранение значения в память
 */
void memory_store(Calculator *calc) {
    calc->memory_value = calc->display_value;
}

/**
 * @brief Извлечение значения из памяти
 */
void memory_recall(Calculator *calc) {
    if (calc->error) {
        calculator_clear(calc);
    }
    calc->display_value = calc->memory_value;
    calc->is_new_input = true;
    calc->has_decimal = false;
    calc->decimal_places = 0;
}

/**
 * @brief Очистка памяти
 */
void memory_clear(Calculator *calc) {
    calc->memory_value = 0.0;
}

/**
 * @brief Добавление к памяти
 */
void memory_add(Calculator *calc) {
    calc->memory_value += calc->display_value;
}

/**
 * @brief Вычитание из памяти
 */
void memory_subtract(Calculator *calc) {
    calc->memory_value -= calc->display_value;
}

/**
 * @brief Вычисление синуса
 */
double calculate_sin(double angle, bool is_radians) {
    if (!is_radians) {
        angle = angle * M_PI / 180.0;
    }
    return sin(angle);
}

/**
 * @brief Вычисление косинуса
 */
double calculate_cos(double angle, bool is_radians) {
    if (!is_radians) {
        angle = angle * M_PI / 180.0;
    }
    return cos(angle);
}

/**
 * @brief Вычисление тангенса
 */
double calculate_tan(double angle, bool is_radians) {
    if (!is_radians) {
        angle = angle * M_PI / 180.0;
    }
    return tan(angle);
}

/**
 * @brief Вычисление десятичного логарифма
 */
double calculate_log(double value) {
    if (value <= 0) {
        return NAN;
    }
    return log10(value);
}

/**
 * @brief Вычисление натурального логарифма
 */
double calculate_ln(double value) {
    if (value <= 0) {
        return NAN;
    }
    return log(value);
}

/**
 * @brief Форматирование числа для отображения
 */
void format_display_value(double value, char *buffer, size_t buffer_size) {
    if (isnan(value) || isinf(value)) {
        snprintf(buffer, buffer_size, "Ошибка");
        return;
    }
    
    // Проверка на очень большие или очень маленькие числа
    if (fabs(value) >= 1e10 || (fabs(value) < 1e-3 && value != 0)) {
        snprintf(buffer, buffer_size, "%.6e", value);
    } else {
        // Удаление незначащих нулей
        char temp[64];
        snprintf(temp, sizeof(temp), "%.10f", value);
        
        // Удаление завершающих нулей
        size_t len = strlen(temp);
        while (len > 0 && temp[len - 1] == '0') {
            len--;
        }
        if (len > 0 && temp[len - 1] == '.') {
            len--;
        }
        
        temp[len] = '\0';
        snprintf(buffer, buffer_size, "%s", temp);
    }
}

