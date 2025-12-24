#ifndef GUI_H
#define GUI_H

#include <gtk/gtk.h>
#include "calculator.h"

/**
 * @brief Структура для хранения виджетов GUI
 */
typedef struct {
    GtkWidget *window;           ///< Главное окно
    GtkWidget *display;          ///< Основной дисплей
    GtkWidget *secondary_display; ///< Дополнительный дисплей
    Calculator *calc;            ///< Указатель на калькулятор
    GtkWidget *buttons[50];       ///< Массив кнопок
} GUI;

/**
 * @brief Инициализация GUI
 * @param gui Указатель на структуру GUI
 * @param calc Указатель на структуру калькулятора
 * @return Указатель на главное окно
 */
GtkWidget* gui_init(GUI *gui, Calculator *calc);

/**
 * @brief Обновление дисплея
 * @param gui Указатель на структуру GUI
 */
void gui_update_display(GUI *gui);

/**
 * @brief Обработчик нажатия кнопки цифры
 * @param widget Виджет кнопки
 * @param data Данные (цифра)
 */
void on_digit_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки операции
 * @param widget Виджет кнопки
 * @param data Данные (символ операции)
 */
void on_operation_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки равно
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_equals_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки очистки
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_clear_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки очистки ввода
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_clear_entry_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки backspace
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_backspace_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки десятичной точки
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_decimal_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки квадратного корня
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_sqrt_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки процента
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_percent_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки обратного значения
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_inverse_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки степени
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_power_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки факториала
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_factorial_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки синуса
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_sin_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки косинуса
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_cos_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки тангенса
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_tan_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки логарифма
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_log_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки натурального логарифма
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_ln_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки константы PI
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_pi_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик нажатия кнопки константы E
 * @param widget Виджет кнопки
 * @param data Данные (не используется)
 */
void on_e_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик работы с памятью
 * @param widget Виджет кнопки
 * @param data Данные (символ операции: 'S', 'R', 'C', '+', '-')
 */
void on_memory_clicked(GtkWidget *widget, gpointer data);

/**
 * @brief Обработчик событий клавиатуры
 * @param widget Виджет окна
 * @param event Событие клавиатуры
 * @param data Данные (указатель на GUI)
 * @return TRUE если событие обработано
 */
gboolean on_key_press(GtkWidget *widget, GdkEventKey *event, gpointer data);

#endif // GUI_H

