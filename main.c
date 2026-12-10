#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "kp.h"

#ifdef _WIN32
#include <windows.h>
#endif

/**
 * Печать текущих параметров контроля.
 * @param q0  - номинальное значение
 * @param lcl - нижняя граница
 * @param ucl - верхняя граница
 */
static void print_settings(double q0, double lcl, double ucl)
{
    printf("Параметры контроля: Q0 = %.2f, LCL = %.2f, UCL = %.2f\n", q0, lcl, ucl);
}

/**
 * Изменение параметров контроля с проверкой ввода.
 * @param q0  - адрес номинального значения
 * @param lcl - адрес нижней границы
 * @param ucl - адрес верхней границы
 * @return 0 при успехе, -1 при некорректном вводе
 */
static int change_settings(double *q0, double *lcl, double *ucl)
{
    double a, b, c;
    printf("Введите Q0 LCL UCL через пробел: ");
    if (scanf("%lf %lf %lf", &a, &b, &c) != 3) {
        fprintf(stderr, "Ошибка: некорректные параметры контроля.\n");
        return -1;
    }
    *q0 = a;
    *lcl = b;
    *ucl = c;
    return 0;
}

/**
 * Обработка одного показания: проверка, вычисление Q, контроль, вывод.
 * @param x   - показание датчика
 * @param lcl - нижняя граница
 * @param ucl - верхняя граница
 */
static void process(double x, double lcl, double ucl)
{
    double q;
    int state;

    if (!is_valid_x(x)) {
        print_row(x, 0.0, -1);
        return;
    }
    q = compute_q(x);
    state = control(q, lcl, ucl);
    print_row(x, q, state);
}

/**
 * Потоковая обработка показаний из потока (без массивов).
 * @param f   - поток (файл или stdin)
 * @param lcl - нижняя граница
 * @param ucl - верхняя граница
 * @return количество обработанных показаний
 */
static int run_stream(FILE *f, double lcl, double ucl)
{
    double x;
    int n = 0;

    printf("%-10s | %-10s | %s\n", "X", "Q", "Состояние");
    printf("-----------|------------|-------------------\n");

    while (read_x(f, &x)) {
        n++;
        process(x, lcl, ucl);
    }

    if (n == 0)
        fprintf(stderr, "Предупреждение: показания отсутствуют.\n");

    statistics();
    return n;
}

/**
 * Открытие файла и запуск потоковой обработки.
 * @param lcl - нижняя граница
 * @param ucl - верхняя граница
 * @return количество обработанных показаний или -1 при ошибке
 */
static int run_file(double lcl, double ucl)
{
    char name[256];
    FILE *f;
    int n;

    printf("Введите имя файла (\"-\" - стандартный ввод): ");
    if (scanf("%255s", name) != 1) {
        fprintf(stderr, "Ошибка: не удалось прочитать имя файла.\n");
        return -1;
    }

    if (name[0] == '-' && name[1] == '\0') {
        f = stdin;
    } else {
        f = fopen(name, "r");
        if (f == NULL) {
            fprintf(stderr, "Ошибка: не удалось открыть файл '%s'.\n", name);
            return -1;
        }
    }

    n = run_stream(f, lcl, ucl);

    if (f != stdin)
        fclose(f);
    return n;
}

int main(void)
{
    double q0 = Q0_DEFAULT;
    double lcl = LCL_DEFAULT;
    double ucl = UCL_DEFAULT;
    int mode;

    setlocale(LC_ALL, "");
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    printf("Курсовой проект: мониторинг температуры охлаждающей жидкости.\n");
    printf("Вариант 8.\n");
    printf("Программа считывает показания X из файла или с клавиатуры,\n");
    printf("вычисляет показатель Q(X), контролирует состояние процесса\n");
    printf("и подготавливает данные для статистического анализа.\n");
    print_settings(q0, lcl, ucl);

    for (;;) {
        printf("\nМЕНЮ:\n");
        printf("  1 - настройки контроля\n");
        printf("  2 - обработка данных из файла\n");
        printf("  3 - обработка данных с клавиатуры\n");
        printf("  0 - выход\n");
        printf("Выбор: ");

        if (scanf("%d", &mode) != 1) {
            fprintf(stderr, "Ошибка: некорректный выбор.\n");
            break;
        }

        if (mode == 0) {
            printf("Завершение работы.\n");
            break;
        } else if (mode == 1) {
            if (change_settings(&q0, &lcl, &ucl) == 0)
                print_settings(q0, lcl, ucl);
        } else if (mode == 2) {
            run_file(lcl, ucl);
        } else if (mode == 3) {
            printf("Вводите показания (Ctrl+Z и Enter - конец ввода):\n");
            run_stream(stdin, lcl, ucl);
        } else {
            fprintf(stderr, "Ошибка: неверный пункт меню.\n");
        }
    }
    return 0;
}

