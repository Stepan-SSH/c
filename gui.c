#include "gui.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef M_E
#define M_E 2.71828182845904523536
#endif

// Глобальная переменная для доступа к GUI из обработчиков
static GUI *g_gui = NULL;

/**
 * @brief Обновление дисплея
 */
void gui_update_display(GUI *gui) {
    char buffer[64];
    
    if (gui->calc->error) {
        gtk_label_set_text(GTK_LABEL(gui->display), gui->calc->error_message);
        gtk_label_set_text(GTK_LABEL(gui->secondary_display), "");
    } else {
        format_display_value(gui->calc->display_value, buffer, sizeof(buffer));
        gtk_label_set_text(GTK_LABEL(gui->display), buffer);
        
        if (gui->calc->operation != '\0') {
            char op_text[32];
            snprintf(op_text, sizeof(op_text), "%.10g %c", gui->calc->operand1, gui->calc->operation);
            gtk_label_set_text(GTK_LABEL(gui->secondary_display), op_text);
        } else {
            gtk_label_set_text(GTK_LABEL(gui->secondary_display), "");
        }
    }
}

/**
 * @brief Обработчик нажатия кнопки цифры
 */
void on_digit_clicked(GtkWidget *widget, gpointer data) {
    int digit = GPOINTER_TO_INT(data);
    calculator_digit(g_gui->calc, digit);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки операции
 */
void on_operation_clicked(GtkWidget *widget, gpointer data) {
    char operation = (char)GPOINTER_TO_INT(data);
    calculator_operation(g_gui->calc, operation);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки равно
 */
void on_equals_clicked(GtkWidget *widget, gpointer data) {
    calculator_equals(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки очистки
 */
void on_clear_clicked(GtkWidget *widget, gpointer data) {
    calculator_clear(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки очистки ввода
 */
void on_clear_entry_clicked(GtkWidget *widget, gpointer data) {
    calculator_clear_entry(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки backspace
 */
void on_backspace_clicked(GtkWidget *widget, gpointer data) {
    calculator_backspace(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки десятичной точки
 */
void on_decimal_clicked(GtkWidget *widget, gpointer data) {
    calculator_decimal(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки квадратного корня
 */
void on_sqrt_clicked(GtkWidget *widget, gpointer data) {
    calculator_sqrt(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки процента
 */
void on_percent_clicked(GtkWidget *widget, gpointer data) {
    calculator_percent(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки обратного значения
 */
void on_inverse_clicked(GtkWidget *widget, gpointer data) {
    calculator_inverse(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки степени
 */
void on_power_clicked(GtkWidget *widget, gpointer data) {
    calculator_operation(g_gui->calc, '^');
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки факториала
 */
void on_factorial_clicked(GtkWidget *widget, gpointer data) {
    calculator_factorial(g_gui->calc);
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки синуса
 */
void on_sin_clicked(GtkWidget *widget, gpointer data) {
    double result = calculate_sin(g_gui->calc->display_value, false);
    if (isnan(result)) {
        g_gui->calc->error = true;
        strcpy(g_gui->calc->error_message, "Ошибка вычисления");
        g_gui->calc->display_value = 0;
    } else {
        g_gui->calc->display_value = result;
        g_gui->calc->is_new_input = true;
    }
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки косинуса
 */
void on_cos_clicked(GtkWidget *widget, gpointer data) {
    double result = calculate_cos(g_gui->calc->display_value, false);
    if (isnan(result)) {
        g_gui->calc->error = true;
        strcpy(g_gui->calc->error_message, "Ошибка вычисления");
        g_gui->calc->display_value = 0;
    } else {
        g_gui->calc->display_value = result;
        g_gui->calc->is_new_input = true;
    }
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки тангенса
 */
void on_tan_clicked(GtkWidget *widget, gpointer data) {
    double result = calculate_tan(g_gui->calc->display_value, false);
    if (isnan(result) || isinf(result)) {
        g_gui->calc->error = true;
        strcpy(g_gui->calc->error_message, "Ошибка вычисления");
        g_gui->calc->display_value = 0;
    } else {
        g_gui->calc->display_value = result;
        g_gui->calc->is_new_input = true;
    }
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки логарифма
 */
void on_log_clicked(GtkWidget *widget, gpointer data) {
    double result = calculate_log(g_gui->calc->display_value);
    if (isnan(result)) {
        g_gui->calc->error = true;
        strcpy(g_gui->calc->error_message, "Логарифм не определен");
        g_gui->calc->display_value = 0;
    } else {
        g_gui->calc->display_value = result;
        g_gui->calc->is_new_input = true;
    }
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки натурального логарифма
 */
void on_ln_clicked(GtkWidget *widget, gpointer data) {
    double result = calculate_ln(g_gui->calc->display_value);
    if (isnan(result)) {
        g_gui->calc->error = true;
        strcpy(g_gui->calc->error_message, "Логарифм не определен");
        g_gui->calc->display_value = 0;
    } else {
        g_gui->calc->display_value = result;
        g_gui->calc->is_new_input = true;
    }
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки константы PI
 */
void on_pi_clicked(GtkWidget *widget, gpointer data) {
    g_gui->calc->display_value = M_PI;
    g_gui->calc->is_new_input = true;
    g_gui->calc->has_decimal = false;
    g_gui->calc->decimal_places = 0;
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик нажатия кнопки константы E
 */
void on_e_clicked(GtkWidget *widget, gpointer data) {
    g_gui->calc->display_value = M_E;
    g_gui->calc->is_new_input = true;
    g_gui->calc->has_decimal = false;
    g_gui->calc->decimal_places = 0;
    gui_update_display(g_gui);
}

/**
 * @brief Обработчик работы с памятью
 */
void on_memory_clicked(GtkWidget *widget, gpointer data) {
    char op = (char)GPOINTER_TO_INT(data);
    switch (op) {
        case 'S': memory_store(g_gui->calc); break;
        case 'R': memory_recall(g_gui->calc); break;
        case 'C': memory_clear(g_gui->calc); break;
        case '+': memory_add(g_gui->calc); break;
        case '-': memory_subtract(g_gui->calc); break;
    }
    gui_update_display(g_gui);
}

/**
 * @brief Создание кнопки с текстом
 */
static GtkWidget* create_button(const char *label, GCallback callback, gpointer data) {
    GtkWidget *button = gtk_button_new_with_label(label);
    g_signal_connect(button, "clicked", callback, data);
    gtk_widget_set_size_request(button, 70, 50);
    return button;
}

/**
 * @brief Инициализация GUI
 */
GtkWidget* gui_init(GUI *gui, Calculator *calc) {
    g_gui = gui;
    gui->calc = calc;
    
    // Создание главного окна
    gui->window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(gui->window), "Калькулятор");
    gtk_window_set_default_size(GTK_WINDOW(gui->window), 400, 500);
    gtk_window_set_resizable(GTK_WINDOW(gui->window), FALSE);
    g_signal_connect(gui->window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    // Подключение обработчика клавиатуры
    g_signal_connect(gui->window, "key-press-event", G_CALLBACK(on_key_press), gui);
    gtk_widget_set_can_focus(gui->window, TRUE);
    
    // Главный контейнер
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(gui->window), main_box);
    gtk_container_set_border_width(GTK_CONTAINER(main_box), 10);
    
    // Дисплеи
    gui->secondary_display = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(gui->secondary_display), 1.0);
    gtk_widget_set_margin_bottom(gui->secondary_display, 5);
    gtk_box_pack_start(GTK_BOX(main_box), gui->secondary_display, FALSE, FALSE, 0);
    
    gui->display = gtk_label_new("0");
    gtk_label_set_xalign(GTK_LABEL(gui->display), 1.0);
    gtk_widget_set_name(gui->display, "display");
    gtk_widget_set_margin_bottom(gui->display, 10);
    gtk_style_context_add_class(gtk_widget_get_style_context(gui->display), "display");
    
    // Стилизация дисплея
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(css_provider,
        "#display {"
        "  font-size: 24px;"
        "  font-weight: bold;"
        "  padding: 10px;"
        "  background-color: #f0f0f0;"
        "  border: 2px solid #ccc;"
        "}", -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css_provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    
    gtk_box_pack_start(GTK_BOX(main_box), gui->display, FALSE, FALSE, 0);
    
    // Сетка для кнопок
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 5);
    gtk_box_pack_start(GTK_BOX(main_box), grid, TRUE, TRUE, 0);
    
    // Панель памяти (строка 0)
    gtk_grid_attach(GTK_GRID(grid), create_button("MC", G_CALLBACK(on_memory_clicked), GINT_TO_POINTER('C')), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("MR", G_CALLBACK(on_memory_clicked), GINT_TO_POINTER('R')), 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("MS", G_CALLBACK(on_memory_clicked), GINT_TO_POINTER('S')), 2, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("M+", G_CALLBACK(on_memory_clicked), GINT_TO_POINTER('+')), 3, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("M-", G_CALLBACK(on_memory_clicked), GINT_TO_POINTER('-')), 4, 0, 1, 1);
    
    // Строка 1: C, ←, %, ÷, x^y
    gtk_grid_attach(GTK_GRID(grid), create_button("C", G_CALLBACK(on_clear_clicked), NULL), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("←", G_CALLBACK(on_backspace_clicked), NULL), 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("%", G_CALLBACK(on_percent_clicked), NULL), 2, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("÷", G_CALLBACK(on_operation_clicked), GINT_TO_POINTER('/')), 3, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("x^y", G_CALLBACK(on_power_clicked), NULL), 4, 1, 1, 1);
    
    // Строка 2: 7, 8, 9, ×, √x
    gtk_grid_attach(GTK_GRID(grid), create_button("7", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(7)), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("8", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(8)), 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("9", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(9)), 2, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("×", G_CALLBACK(on_operation_clicked), GINT_TO_POINTER('*')), 3, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("√x", G_CALLBACK(on_sqrt_clicked), NULL), 4, 2, 1, 1);
    
    // Строка 3: 4, 5, 6, -, sin
    gtk_grid_attach(GTK_GRID(grid), create_button("4", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(4)), 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("5", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(5)), 1, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("6", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(6)), 2, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("-", G_CALLBACK(on_operation_clicked), GINT_TO_POINTER('-')), 3, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("sin", G_CALLBACK(on_sin_clicked), NULL), 4, 3, 1, 1);
    
    // Строка 4: 1, 2, 3, +, cos
    gtk_grid_attach(GTK_GRID(grid), create_button("1", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(1)), 0, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("2", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(2)), 1, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("3", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(3)), 2, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("+", G_CALLBACK(on_operation_clicked), GINT_TO_POINTER('+')), 3, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("cos", G_CALLBACK(on_cos_clicked), NULL), 4, 4, 1, 1);
    
    // Строка 5: 0, ., =, tan, 1/x
    gtk_grid_attach(GTK_GRID(grid), create_button("0", G_CALLBACK(on_digit_clicked), GINT_TO_POINTER(0)), 0, 5, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button(".", G_CALLBACK(on_decimal_clicked), NULL), 1, 5, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("=", G_CALLBACK(on_equals_clicked), NULL), 2, 5, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("tan", G_CALLBACK(on_tan_clicked), NULL), 3, 5, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("1/x", G_CALLBACK(on_inverse_clicked), NULL), 4, 5, 1, 1);
    
    // Дополнительная строка для научных функций
    gtk_grid_attach(GTK_GRID(grid), create_button("log", G_CALLBACK(on_log_clicked), NULL), 0, 6, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("ln", G_CALLBACK(on_ln_clicked), NULL), 1, 6, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("π", G_CALLBACK(on_pi_clicked), NULL), 2, 6, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("e", G_CALLBACK(on_e_clicked), NULL), 3, 6, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), create_button("n!", G_CALLBACK(on_factorial_clicked), NULL), 4, 6, 1, 1);
    
    gui_update_display(gui);
    
    return gui->window;
}

/**
 * @brief Обработчик событий клавиатуры
 */
gboolean on_key_press(GtkWidget *widget, GdkEventKey *event, gpointer data) {
    GUI *gui = (GUI*)data;
    guint keyval = event->keyval;
    
    // Цифры 0-9
    if (keyval >= GDK_KEY_0 && keyval <= GDK_KEY_9) {
        calculator_digit(gui->calc, keyval - GDK_KEY_0);
        gui_update_display(gui);
        return TRUE;
    }
    
    // Операции
    switch (keyval) {
        case GDK_KEY_plus:
        case GDK_KEY_KP_Add:
            calculator_operation(gui->calc, '+');
            gui_update_display(gui);
            return TRUE;
        case GDK_KEY_minus:
        case GDK_KEY_KP_Subtract:
            calculator_operation(gui->calc, '-');
            gui_update_display(gui);
            return TRUE;
        case GDK_KEY_asterisk:
        case GDK_KEY_KP_Multiply:
            calculator_operation(gui->calc, '*');
            gui_update_display(gui);
            return TRUE;
        case GDK_KEY_slash:
        case GDK_KEY_KP_Divide:
            calculator_operation(gui->calc, '/');
            gui_update_display(gui);
            return TRUE;
        case GDK_KEY_equal:
        case GDK_KEY_KP_Equal:
        case GDK_KEY_Return:
        case GDK_KEY_KP_Enter:
            calculator_equals(gui->calc);
            gui_update_display(gui);
            return TRUE;
        case GDK_KEY_period:
        case GDK_KEY_KP_Decimal:
            calculator_decimal(gui->calc);
            gui_update_display(gui);
            return TRUE;
        case GDK_KEY_BackSpace:
            calculator_backspace(gui->calc);
            gui_update_display(gui);
            return TRUE;
        case GDK_KEY_Escape:
            calculator_clear(gui->calc);
            gui_update_display(gui);
            return TRUE;
    }
    
    return FALSE;
}

