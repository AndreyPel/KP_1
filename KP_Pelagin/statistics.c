#include <math.h>
#include "statistics.h"

/** Подсчитывает число значений q_values строго меньше базового q0.
   count — число элементов. Возвращает количество; для пустого набора — 0. */
int count_below_q0(const double q_values[], int count, double q0)
{
    int i, below = 0;

    if (!q_values || count <= 0)
        return 0;

    for (i = 0; i < count; i++)
    {
        if (q_values[i] < q0)
            below++;
    }
    return below;
}

/** Вычисляет среднее абсолютное отклонение count значений q_values от q0.
   Возвращает сумму |Q[i] - q0| / count; при пустом наборе — NAN. */
double average_absolute_deviation(const double q_values[], int count, double q0)
{
    int i;
    double sum_dev = 0.0;

    if (!q_values || count <= 0)
        return NAN;

    for (i = 0; i < count; i++)
        sum_dev += fabs(q_values[i] - q0);

    return sum_dev / count;
}

/** Вычисляет две статистические характеристики первых не более 30 значений Q.
   q_values — массив, count — число доступных элементов, q0 — база сравнения.
   Возвращает Statistics; для пустого набора среднее не определено (NAN). */
Statistics compute_statistics(const double q_values[], int count, double q0)
{
    Statistics stats = { 0, 0, NAN };

    if (!q_values || count <= 0)
        return stats;

    if (count > STATISTICS_LIMIT)
        count = STATISTICS_LIMIT;

    stats.analyzed = count;
    stats.count_below = count_below_q0(q_values, count, q0);
    stats.avg_dev = average_absolute_deviation(q_values, count, q0);
    return stats;
}
