#define _CRT_SECURE_NO_WARNINGS
#include "kp.h"
#include <math.h>

int is_valid_x(double x)
{
    if (x < X_MIN || x > X_MAX)
        return 0;
    return 1;
}

int read_x(FILE* f, double* x)
{
    char line[256];
    while (fgets(line, sizeof(line), f) != NULL) {
        if (sscanf(line, "%lf", x) == 1)
            return 1;
    }
    return 0;
}

double compute_q(double x)
{
    if (x < 20.0)
        return 6.0 * sqrt((x - 20.0) + 1.0) + 5.0;
    else if (x <= 32.0)
        return 2.0 * (x - 26.0) + 50.0;
    else
        return 0.25 * (x - 32.0) * (x - 32.0) + 55.0;
}

int control(double q, double lcl, double ucl)
{
    if (q < lcl || q > ucl)
        return ST_WARN;
    return ST_NORM;
}

const char* state_name(int state)
{
    if (state == ST_NORM)
        return "НОРМА";
    if (state == ST_WARN)
        return "ПРЕДУПРЕЖДЕНИЕ";
    return "НЕИЗВЕСТНО";
}

void print_header(void)
{
    printf("%-10s | %-10s | %s\n", "X", "Q", "Состояние");
    printf("-----------|------------|-------------------\n");
}

void print_row(double x, double q, int state)
{
    if (state < 0)
        printf("%-10.2f | %-10s | ОШИБКА (вне диапазона)\n", x, "-");
    else
        printf("%-10.2f | %-10.2f | %s\n", x, q, state_name(state));
}

void statistics(const double* q, int n)
{
    /* TODO: реализовать на КТ2 - среднее, min, max, размах, приросты */
    printf("Статистика: модуль расчета будет реализован на следующем этапе (КТ2).\n");
    printf("Накоплено значений Q: %d\n", n);
    (void)q;
}
