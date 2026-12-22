#define _CRT_SECURE_NO_WARNINGS
#include "kp.h"
#include <locale.h>
#include <windows.h>

int main(void)
{
    ControlParams params = { Q0_DEFAULT, LCL_DEFAULT, UCL_DEFAULT };
    int mode;
    setlocale(LC_ALL, "");
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    puts("Курсовой проект: мониторинг температуры охлаждающей жидкости.");
    puts("Вариант 8.");
    puts("Программа вычисляет Q(X) и проверяет его по границам нормы.");
    print_settings(params);
    for (;;) {
        puts("\nМЕНЮ:");
        puts("  1 - настройки контроля");
        puts("  2 - обработка данных из файла");
        puts("  3 - обработка данных с клавиатуры");
        puts("  0 - выход");
        printf("Выбор: ");
        ReadStatus st = read_menu_choice(&mode);
        if (st == READ_END || st == READ_IO_ERROR)
            break;
        if (st == READ_FORMAT_ERROR) {
            fprintf(stderr, "Ошибка: некорректный выбор.\n");
            continue;
        }
        if (mode == 0)
            break;
        switch (mode) {
        case 1:
            change_settings(&params);
            break;
        case 2:
            run_file(params);
            break;
        case 3:
            run_stream(stdin, params);
            break;
        default:
            fprintf(stderr, "Ошибка: неверный пункт меню.\n");
            break;
        }
    }
    puts("Завершение работы.");
    return 0;
}



