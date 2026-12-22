#include "kp.h"
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

/** Накопленные показания Q. */
double q_values[100];
int q_count = 0;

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

/** Пропускает сигнатуру UTF-8 (BOM) в начале файла. */
static void skip_bom(FILE* f)
{
    long start = ftell(f);
    int b1 = fgetc(f);
    int b2 = fgetc(f);
    int b3 = fgetc(f);
    if (b1 == 0xEF && b2 == 0xBB && b3 == 0xBF)
        return;
    if (start >= 0)
        fseek(f, start, SEEK_SET);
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
    char token[64];
    int n = 0;
    int ch;
    /* пропускаем всё, что не может начинать число (BOM, мусор, пробелы) */
    while ((ch = fgetc(f)) != EOF) {
        if (ch == 0)
            continue;
        if ((ch >= '0' && ch <= '9') || ch == '-' || ch == '+' || ch == '.')
            break;
    }
    if (ch == EOF)
        return READ_END;
    token[n++] = (char)ch;
    while ((ch = fgetc(f)) != EOF) {
        if (ch == 0)
            continue;
        if ((ch >= '0' && ch <= '9') || ch == '.' || ch == '-' || ch == '+' ||
            ch == 'e' || ch == 'E') {
            if (n < 63)
                token[n++] = (char)ch;
        }
        else {
            break;
        }
    }
    token[n] = '\0';
    *x = atof(token);
    return READ_OK;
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
    if (q_count < 100)
        q_values[q_count++] = q;
}

/** Считает и печатает статистику приростов по накопленным Q. */
void print_statistics(void)
{
    int i;
    double sum = 0.0;
    double inc;
    double max_inc;
    double min_inc;
    if (q_count < 2) {
        printf("Статистика: данных мало\n");
        return;
    }
    max_inc = q_values[1] - q_values[0];
    min_inc = max_inc;
    for (i = 1; i < q_count; i++) {
        inc = q_values[i] - q_values[i - 1];
        sum += fabs(inc);
        if (inc > max_inc)
            max_inc = inc;
        if (inc < min_inc)
            min_inc = inc;
    }
    printf("Статистика по %d показаниям:\n", q_count);
    printf("средний абсолютный прирост = %.2f\n", sum / (q_count - 1));
    printf("максимальный прирост = %.2f\n", max_inc);
    printf("минимальный прирост = %.2f\n", min_inc);
}

void run_stream(FILE* f, ControlParams params)
{
    double x;
    size_t count = 0;
    ReadStatus result;

    q_count = 0;
    if (f == stdin) {
        puts("Введите показания температуры, разделяя их пробелами или Enter.");
        puts("Конец ввода: Ctrl+Z и Enter.");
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
    print_statistics();
}

void run_file(ControlParams params)
{
    char name[256];
    printf("Введите имя файла: ");
    int count = fscanf(stdin, "%255s", name);
    int line_ok = finish_line();
    if (count != 1 || !line_ok) {
        fprintf(stderr, "Ошибка: введите одно имя файла без пробелов.\n");
        return;
    }

    FILE* f = fopen(name, "r");
    if (f == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть файл '%s'.\n", name);
        return;
    }

    skip_bom(f);
    run_stream(f, params);
    fclose(f);
}



