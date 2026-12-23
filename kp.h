#ifndef KP_H
#define KP_H

#include <stdio.h>

#define X_MIN 10.0
#define X_MAX 50.0

#define Q0_DEFAULT 50.0
#define LCL_DEFAULT 40.0
#define UCL_DEFAULT 60.0

/** Параметры, которые пользователь может изменить в меню. */
typedef struct {
    double q0;
    double lcl;
    double ucl;
} ControlParams;

/** Итог контроля одного допустимого показания. */
typedef enum {
    ST_NORM,
    ST_ALARM,
    ST_ERROR
} ProcessState;

/** Результат попытки считать одно показание. */
typedef enum {
    READ_OK,
    READ_END,
    READ_FORMAT_ERROR,
    READ_IO_ERROR
} ReadStatus;

/** Накопленные показания Q и их число. */
extern double q_values[100];
extern int q_count;

/** @param params текущие параметры контроля */
void print_settings(ControlParams params);

/** @param params адрес параметров; неверный ввод не меняет значения */
void change_settings(ControlParams* params);

/**
 * @param mode адрес для номера пункта
 * @return READ_OK при успехе, READ_FORMAT_ERROR при неверном выборе, READ_END в конце ввода
 */
ReadStatus read_menu_choice(int* mode);

/** @param x показание в градусах Цельсия @return 1 для допустимого X, иначе 0 */
int is_valid_x(double x);

/**
 * @param f входной поток
 * @param x адрес для считанного числа
 * @return READ_OK при чтении числа, READ_END в конце потока
 */
ReadStatus read_x(FILE* f, double* x);

/** @param x допустимое показание @return вычисленный показатель Q */
double compute_q(double x);

/** @param q показатель Q @param params параметры контроля @return состояние */
ProcessState control(double q, ControlParams params);

/** @param state состояние @return его название для вывода */
const char* state_name(ProcessState state);

/** @param x показание @param q вычисленный показатель @param state состояние */
void print_result_row(double x, double q, ProcessState state);

/** @param x показание за пределами допустимых значений */
void print_error_row(double x);

/** @param x считанное показание @param params параметры контроля */
int process(double x, ControlParams params);

/** Печатает статистику приростов по накопленным Q. */
void print_statistics(void);

/** Печатает заголовок таблицы результатов. */
void print_table_header(void);

/** @param f файл или стандартный ввод @param params параметры контроля */
int run_stream(FILE* f, ControlParams params);

/** @param params параметры контроля для обработки выбранного источника */
void run_file(ControlParams params);

#endif


