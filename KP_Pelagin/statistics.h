#ifndef STATISTICS_H
#define STATISTICS_H

#define STATISTICS_LIMIT 30

/** Результаты анализа выбранной части массива Q. */
typedef struct
{
    int analyzed;
    int count_below;
    double avg_dev;
} Statistics;

/** Подсчитывает число элементов q_values[0..count-1] строго ниже q0.
   Возвращает количество; при пустом наборе — 0. */
int count_below_q0(const double q_values[], int count, double q0);

/** Вычисляет среднее абсолютное отклонение count элементов q_values от q0.
   Возвращает среднее отклонение; при пустом наборе — NAN. */
double average_absolute_deviation(const double q_values[], int count, double q0);

/** Анализирует первые не более STATISTICS_LIMIT элементов относительно q0.
   Возвращает структуру Statistics; при пустом наборе analyzed = 0,
   count_below = 0, avg_dev = NAN. */
Statistics compute_statistics(const double q_values[], int count, double q0);

#endif
