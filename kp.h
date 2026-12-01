#ifndef KP_H
#define KP_H

#include <stdio.h>

/* Диапазон допустимых показаний датчика (вариант 8), градусы C */
#define X_MIN 10.0
#define X_MAX 50.0

/* Значения по умолчанию для контроля */
#define Q0_DEFAULT  50.0
#define LCL_DEFAULT 40.0
#define UCL_DEFAULT 60.0

/* Коды состояний процесса */
#define ST_NORM 0
#define ST_WARN 1

/**
 * Проверка допустимости показания датчика.
 * @param x - показание датчика, градусы C
 * @return 1, если X в диапазоне [X_MIN, X_MAX], иначе 0
 */
int is_valid_x(double x);

/**
 * Чтение одного показания из файла.
 * @param f - указатель на открытый файл
 * @param x - адрес, куда записать прочитанное значение
 * @return 1 при успешном чтении, 0 при ошибке или конце файла
 */
int read_x(FILE* f, double* x);

/**
 * Преобразование показания X в индикатор процесса Q.
 * @param x - показание датчика, градусы C
 * @return значение Q
 */
double compute_q(double x);

/**
 * Оперативный контроль значения Q по границам LCL и UCL.
 * @param q   - текущее значение Q
 * @param lcl - нижняя граница нормы
 * @param ucl - верхняя граница нормы
 * @return код состояния ST_NORM или ST_WARN
 */
int control(double q, double lcl, double ucl);

/**
 * Название состояния по его коду.
 * @param state - код состояния
 * @return строка с названием состояния
 */
const char* state_name(int state);

/**
 * Печать заголовка таблицы результатов.
 */
void print_header(void);

/**
 * Печать одной строки таблицы результатов.
 * @param x     - показание датчика
 * @param q     - значение Q
 * @param state - код состояния (или -1 для строки с ошибкой)
 */
void print_row(double x, double q, int state);

/**
 * Статистический анализ массива Q (заглушка, реализация на КТ2).
 * @param q - массив значений Q
 * @param n - количество элементов
 */
void statistics(const double* q, int n);

#endif
