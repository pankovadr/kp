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

        int choice_status = read_menu_choice(&mode);
        if (choice_status == EOF)
            break;
        if (choice_status != 1) {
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

        if (feof(stdin) || ferror(stdin))
            break;
    }

    puts("Завершение работы.");
    return 0;
}


