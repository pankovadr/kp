#include "kp.h"
#include <ctype.h>
#include <math.h>
#include <string.h>

/** Убирает остаток строки меню. @return 1, если остались только пробелы */
static int finish_line(void)
{
    int c;
    int only_space = 1;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (!isspace((unsigned char)c))
            only_space = 0;
    }
    return only_space;
}

void print_settings(ControlParams params)
{
    printf("Параметры контроля: Q0 = %.2f, LCL = %.2f, UCL = %.2f\n",
        params.q0, params.lcl, params.ucl);
}

void change_settings(ControlParams* params)
{
    ControlParams candidate;
    print_settings(*params);
    printf("Введите Q0 LCL UCL через пробел: ");
    int count = fscanf(stdin, "%lf %lf %lf",
        &candidate.q0, &candidate.lcl, &candidate.ucl);
    int line_ok = finish_line();
    if (count != 3 || !line_ok || !isfinite(candidate.q0) ||
        !isfinite(candidate.lcl) || !isfinite(candidate.ucl) ||
        candidate.lcl >= candidate.ucl) {
        fprintf(stderr, "Ошибка: нужны три конечных числа и LCL < UCL.\n");
        return;
    }
    *params = candidate;
    print_settings(*params);
}

int read_menu_choice(int* mode)
{
    int result = fscanf(stdin, " %1d", mode);
    if (result == EOF)
        return EOF;
    int line_ok = finish_line();
    return result == 1 && line_ok;
}

int is_valid_x(double x)
{
    return x >= X_MIN && x <= X_MAX;
}

ReadStatus read_x(FILE* f, double* x)
{
    int result = fscanf(f, "%lf", x);
    if (result == EOF)
        return ferror(f) ? READ_IO_ERROR : READ_END;
    if (result != 1 || !isfinite(*x))
        return READ_FORMAT_ERROR;
    /* Проверка разделителя: запись 7abc не должна считаться числом 7. */
    char separator[2];
    int boundary = fscanf(f, "%1[ \t\r\n\v\f]", separator);
    if (boundary == EOF && ferror(f))
        return READ_IO_ERROR;
    return boundary == 0 ? READ_FORMAT_ERROR : READ_OK;
}

double compute_q(double x)
{
    if (x < 20.0)
        return 6.0 * sqrt(fabs(x - 20.0)) + 5.0;
    if (x <= 32.0)
        return 2.0 * (x - 26.0) + 50.0;
    return 0.25 * (x - 32.0) * (x - 32.0) + 55.0;
}

ProcessState control(double q, ControlParams params)
{
    return q >= params.lcl && q <= params.ucl ? ST_NORM : ST_ALARM;
}

const char* state_name(ProcessState state)
{
    return state == ST_NORM ? "НОРМА" : "ТРЕВОГА";
}

void print_result_row(double x, double q, ProcessState state)
{
    printf("%-10.2f | %-10.2f | %s\n", x, q, state_name(state));
}

void print_error_row(double x)
{
    printf("%-10.2f | %-10s | ОШИБКА (вне диапазона 10–50 °C)\n", x, "-");
}

void process(double x, ControlParams params)
{
    if (!is_valid_x(x)) {
        print_error_row(x);
        return;
    }
    double q = compute_q(x);
    print_result_row(x, q, control(q, params));
}

void run_stream(FILE* f, ControlParams params)
{
    double x;
    size_t count = 0;
    ReadStatus result;

    if (f == stdin) {
        puts("Введите показания температуры, разделяя их пробелами или Enter.");
        puts("Конец ввода: Ctrl+Z и Enter (Windows), Ctrl+D (Linux/macOS).");
    }
    printf("%-10s | %-10s | %s\n", "X", "Q", "Состояние");
    puts("-----------|------------|-------------------");

    while ((result = read_x(f, &x)) == READ_OK) {
        ++count;
        process(x, params);
    }

    if (result == READ_FORMAT_ERROR) {
        if (f == stdin)
            finish_line();
        fprintf(stderr, "Ошибка формата: обработка остановлена.\n");
    }
    else if (result == READ_IO_ERROR) {
        fprintf(stderr, "Ошибка чтения входного потока.\n");
    }
    else if (count == 0) {
        fprintf(stderr, "Предупреждение: показания отсутствуют.\n");
    }

    printf("Прочитано числовых показаний: %zu\n", count);
}

void run_file(ControlParams params)
{
    char name[256];
    printf("Введите имя файла (\"-\" - стандартный ввод): ");
    int count = fscanf(stdin, "%255s", name);
    int line_ok = finish_line();
    if (count != 1 || !line_ok) {
        fprintf(stderr, "Ошибка: введите одно имя файла без пробелов.\n");
        return;
    }

    if (strcmp(name, "-") == 0) {
        run_stream(stdin, params);
        return;
    }

    FILE* f = fopen(name, "r");
    if (f == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть файл '%s'.\n", name);
        return;
    }

    run_stream(f, params);
    fclose(f);
}


