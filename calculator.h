#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Структура для хранения состояния калькулятора
 */
typedef struct {
    double display_value;      ///< Текущее значение на дисплее
    double memory_value;       ///< Значение в памяти
    double operand1;          ///< Первый операнд
    double operand2;          ///< Второй операнд
    char operation;           ///< Текущая операция
    char prev_operation;      ///< Предыдущая операция
    bool is_new_input;        ///< Флаг нового ввода
    bool has_decimal;         ///< Флаг десятичной точки
    int decimal_places;       ///< Количество знаков после запятой
    bool error;               ///< Флаг ошибки
    char error_message[64];   ///< Сообщение об ошибке
} Calculator;

/**
 * @brief Инициализация калькулятора
 * @param calc Указатель на структуру калькулятора
 */
void calculator_init(Calculator *calc);

/**
 * @brief Добавление цифры
 * @param calc Указатель на структуру калькулятора
 * @param digit Цифра (0-9)
 */
void calculator_digit(Calculator *calc, int digit);

/**
 * @brief Добавление десятичной точки
 * @param calc Указатель на структуру калькулятора
 */
void calculator_decimal(Calculator *calc);

/**
 * @brief Установка операции
 * @param calc Указатель на структуру калькулятора
 * @param operation Символ операции (+, -, *, /, ^)
 */
void calculator_operation(Calculator *calc, char operation);

/**
 * @brief Выполнение вычисления
 * @param calc Указатель на структуру калькулятора
 */
void calculator_equals(Calculator *calc);

/**
 * @brief Полная очистка калькулятора
 * @param calc Указатель на структуру калькулятора
 */
void calculator_clear(Calculator *calc);

/**
 * @brief Очистка текущего ввода
 * @param calc Указатель на структуру калькулятора
 */
void calculator_clear_entry(Calculator *calc);

/**
 * @brief Удаление последнего символа
 * @param calc Указатель на структуру калькулятора
 */
void calculator_backspace(Calculator *calc);

/**
 * @brief Вычисление квадратного корня
 * @param calc Указатель на структуру калькулятора
 */
void calculator_sqrt(Calculator *calc);

/**
 * @brief Вычисление процента
 * @param calc Указатель на структуру калькулятора
 */
void calculator_percent(Calculator *calc);

/**
 * @brief Вычисление обратного значения (1/x)
 * @param calc Указатель на структуру калькулятора
 */
void calculator_inverse(Calculator *calc);

/**
 * @brief Возведение в степень
 * @param calc Указатель на структуру калькулятора
 * @param exponent Показатель степени
 */
void calculator_power(Calculator *calc, double exponent);

/**
 * @brief Вычисление факториала
 * @param calc Указатель на структуру калькулятора
 */
void calculator_factorial(Calculator *calc);

/**
 * @brief Сохранение значения в память
 * @param calc Указатель на структуру калькулятора
 */
void memory_store(Calculator *calc);

/**
 * @brief Извлечение значения из памяти
 * @param calc Указатель на структуру калькулятора
 */
void memory_recall(Calculator *calc);

/**
 * @brief Очистка памяти
 * @param calc Указатель на структуру калькулятора
 */
void memory_clear(Calculator *calc);

/**
 * @brief Добавление к памяти
 * @param calc Указатель на структуру калькулятора
 */
void memory_add(Calculator *calc);

/**
 * @brief Вычитание из памяти
 * @param calc Указатель на структуру калькулятора
 */
void memory_subtract(Calculator *calc);

/**
 * @brief Вычисление синуса
 * @param angle Угол
 * @param is_radians true если угол в радианах, false если в градусах
 * @return Результат вычисления
 */
double calculate_sin(double angle, bool is_radians);

/**
 * @brief Вычисление косинуса
 * @param angle Угол
 * @param is_radians true если угол в радианах, false если в градусах
 * @return Результат вычисления
 */
double calculate_cos(double angle, bool is_radians);

/**
 * @brief Вычисление тангенса
 * @param angle Угол
 * @param is_radians true если угол в радианах, false если в градусах
 * @return Результат вычисления
 */
double calculate_tan(double angle, bool is_radians);

/**
 * @brief Вычисление десятичного логарифма
 * @param value Значение
 * @return Результат вычисления
 */
double calculate_log(double value);

/**
 * @brief Вычисление натурального логарифма
 * @param value Значение
 * @return Результат вычисления
 */
double calculate_ln(double value);

/**
 * @brief Форматирование числа для отображения
 * @param value Значение для форматирования
 * @param buffer Буфер для результата
 * @param buffer_size Размер буфера
 */
void format_display_value(double value, char *buffer, size_t buffer_size);

#endif // CALCULATOR_H

