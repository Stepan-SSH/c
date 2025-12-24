#include <gtk/gtk.h>
#include "calculator.h"
#include "gui.h"

/**
 * @brief Главная функция программы
 */
int main(int argc, char *argv[]) {
    Calculator calc;
    GUI gui;
    
    // Инициализация GTK
    gtk_init(&argc, &argv);
    
    // Инициализация калькулятора
    calculator_init(&calc);
    
    // Инициализация GUI
    gui_init(&gui, &calc);
    
    // Отображение окна
    gtk_widget_show_all(gui.window);
    
    // Запуск главного цикла GTK
    gtk_main();
    
    return 0;
}

