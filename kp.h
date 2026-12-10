#ifndef KP_H
#define KP_H

#include <stdio.h>

/* Допустимый диапазон показаний датчика, градусы C */
#define X_MIN 10.0
#define X_MAX 50.0

/* Параметры контроля по умолчанию */
#define Q0_DEFAULT  50.0
#define LCL_DEFAULT 40.0
#define UCL_DEFAULT 60.0

/* Коды состояний процесса */
#define ST_NORM  0
#define ST_ALARM 1

/**
 * Проверка допустимости показания датчика.
 * @param x - показание датчика, градусы C
 * @return 1, если X в диапазоне [X_MIN, X_MAX], иначе 0
 */
int is_valid_x(double x);

/**
 * Чтение одного показания из потока.
 * @param f - указатель на поток (файл или stdin)
 * @param x - адрес, куда записать прочитанное значение
 * @return 1 при успешном чтении, 0 в конце потока или при отсутствии числа
 */
int read_x(FILE *f, double *x);

/**
 * Преобразование показания X в показатель Q.
 * @param x - показание датчика, градусы C
 * @return значение Q
 */
double compute_q(double x);

/**
 * Оперативный контроль значения Q по границам LCL и UCL.
 * @param q   - текущее значение Q
 * @param lcl - нижняя граница нормы
 * @param ucl - верхняя граница нормы
 * @return код состояния ST_NORM или ST_ALARM
 */
int control(double q, double lcl, double ucl);

/**
 * Название состояния по его коду.
 * @param state - код состояния
 * @return строка с названием состояния
 */
const char *state_name(int state);

/**
 * Печать одной строки результатов контроля.
 * @param x     - показание датчика
 * @param q     - значение Q
 * @param state - код состояния (или -1 для строки с ошибкой)
 */
void print_row(double x, double q, int state);

/**
 * Статистический анализ (заглушка, реализация на следующем этапе).
 */
void statistics(void);

#endif

