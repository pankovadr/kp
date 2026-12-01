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
    printf("Текущие настройки контроля:\n");
    printf("  Q0  = %.2f\n", q0);
    printf("  LCL = %.2f\n", lcl);
    printf("  UCL = %.2f\n", ucl);
}

/**
 * Изменение параметров контроля с клавиатуры.
 * @param q0  - адрес номинального значения
 * @param lcl - адрес нижней границы
 * @param ucl - адрес верхней границы
 */
static void change_settings(double* q0, double* lcl, double* ucl)
{
    printf("Введите Q0: ");
    scanf("%lf", q0);
    printf("Введите LCL: ");
    scanf("%lf", lcl);
    printf("Введите UCL: ");
    scanf("%lf", ucl);
}

/**
 * Обработка показаний из файла.
 * @param path - имя файла с данными
 * @param lcl  - нижняя граница
 * @param ucl  - верхняя граница
 * @return количество обработанных строк или -1 при ошибке открытия
 */
static int run_file(const char* path, double lcl, double ucl)
{
    FILE* f;
    double x, q;
    double qs[1000];
    int state, n = 0, m = 0;

    f = fopen(path, "r");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл '%s'\n", path);
        return -1;
    }

    print_header();
    while (read_x(f, &x)) {
        n++;
        if (!is_valid_x(x)) {
            print_row(x, 0.0, -1);
            continue;
        }
        q = compute_q(x);
        state = control(q, lcl, ucl);
        print_row(x, q, state);
        if (m < 1000)
            qs[m++] = q;
    }
    fclose(f);

    if (n == 0)
        printf("Файл пуст.\n");
    statistics(qs, m);
    return n;
}

/**
 * Обработка показаний в ручном режиме.
 * @param lcl - нижняя граница
 * @param ucl - верхняя граница
 * @return количество введённых показаний
 */
static int run_manual(double lcl, double ucl)
{
    double x, q;
    int state, n = 0;

    printf("Ручной режим. Введите X (0 - выход):\n");
    print_header();
    for (;;) {
        printf("X > ");
        if (scanf("%lf", &x) != 1)
            break;
        if (x == 0.0)
            break;
        n++;
        if (!is_valid_x(x)) {
            print_row(x, 0.0, -1);
            continue;
        }
        q = compute_q(x);
        state = control(q, lcl, ucl);
        print_row(x, q, state);
    }
    return n;
}

int main(void)
{
    double q0 = Q0_DEFAULT;
    double lcl = LCL_DEFAULT;
    double ucl = UCL_DEFAULT;
    int mode;

    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
#endif
    printf("Курсовой проект: мониторинг температуры охлаждающей жидкости\n");
    printf("Вариант 8\n");

    for (;;) {
        printf("\nМЕНЮ:\n");
        printf("  1 - настройки контроля\n");
        printf("  2 - обработка файла\n");
        printf("  3 - ручной ввод\n");
        printf("  0 - выход\n");
        printf("Выбор: ");
        if (scanf("%d", &mode) != 1)
            break;

        if (mode == 0) {
            printf("Завершение работы.\n");
            break;
        }
        else if (mode == 1) {
            print_settings(q0, lcl, ucl);
            change_settings(&q0, &lcl, &ucl);
            print_settings(q0, lcl, ucl);
        }
        else if (mode == 2) {
            run_file("input.txt", lcl, ucl);
        }
        else if (mode == 3) {
            run_manual(lcl, ucl);
        }
        else {
            printf("Неверный выбор.\n");
        }
    }
    return 0;
}
