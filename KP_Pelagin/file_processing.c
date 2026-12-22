#include <stdio.h>
#include <math.h>
#include "file_processing.h"
#include "calculations.h"
#include "statistics.h"

/** Считывает одно число из потока f в переменную x.
   При некорректном числе дочитывает ошибочную строку.
   Возвращает 1 при успехе, 0 при конце потока, -1 при ошибке. */
int read_value(FILE* f, double* x)
{
    int status;

    status = fscanf(f, "%lf", x);
    if (status == EOF && feof(f) && !ferror(f))
        return 0;
    if (ferror(f))
        return -1;
    if (status != 1 || !isfinite(*x))
    {
        finish_input_line(f);
        return -1;
    }
    return 1;
}

/** Дочитывает строку потока f до '\n' или EOF.
   Возвращает 0, если остались только пробельные символы,
   -1 при наличии лишних символов или ошибке чтения. */
int finish_input_line(FILE* f)
{
    int c, result = 0;

    while ((c = fgetc(f)) != '\n' && c != EOF)
    {
        if (c != ' ' && c != '\t' && c != '\r' && c != '\v' && c != '\f')
            result = -1;
    }
    if (ferror(f))
        return -1;
    return result;
}

/** Считывает одно число меню из f в x через read_value.
   Дочитывает строку, чтобы неверный ввод не повторялся.
   Возвращает 1 при успехе, 0 при EOF, -1 при ошибке. */
int read_menu_value(FILE* f, double* x)
{
    int status, line_status;

    status = read_value(f, x);
    if (status != 1)
        return status;
    line_status = finish_input_line(f);
    if (line_status == -1)
        return -1;
    return 1;
}

/** Считывает из f имя файла без пробелов в fname (до 255 байт).
   Возвращает 1 при успехе, 0 при EOF, -1 при ошибке или лишнем тексте. */
int read_filename(FILE* f, char* fname)
{
    int status, line_status;

    status = fscanf(f, "%255s", fname);
    if (status == EOF && feof(f) && !ferror(f))
        return 0;
    line_status = finish_input_line(f);
    if (status != 1 || line_status == -1)
        return -1;
    return 1;
}

/** Записывает в поток out строку num: измерение x, значение q,
   состояние state и сигнал signal.
   Возвращает 0 при успешной записи, -1 при ошибке вывода. */
int write_record(FILE* out, int num, double x, double q,
    enum State state, enum Signal signal)
{
    const char* state_text;
    const char* control_text;

    if (state == STATE_NORMAL)
        state_text = "Норма     ";
    else
        state_text = "Отклонение";
    if (signal == SIGNAL_CHANGE)
        control_text = "СИГНАЛ: резкое изменение Q!";
    else
        control_text = "OK";

    if (fprintf(out, " %6d | %10.4f | %10.4f | %s | %s\n",
        num, x, q, state_text, control_text) < 0)
        return -1;
    return 0;
}

/** Последовательно читает поток f, выполняет контроль по q0 и dq_max.
   mode определяет вывод записей и дополнительной статистики.
   Для stdin значение INPUT_END завершает ввод, не являясь измерением.
   Возвращает PROCESS_OK, PROCESS_EMPTY или PROCESS_ERROR. Поток не закрывает. */
int process_stream(FILE* f, double q0, double dq_max, int mode)
{
    int total = 0, processed = 0, errors = 0, deviations = 0, signals = 0;
    int status, result = PROCESS_OK;
    double x, q, q_prev = 0.0;
    enum State state;
    enum Signal signal;
    double q_values[STATISTICS_LIMIT];
    int count = 0;
    Statistics stats;

    printf("Q0 = %.2f, dQmax = %.2f\n", q0, dq_max);
    if (mode != MODE_CONTROL)
    {
        printf(" Запись |     X      |     Q      | Состояние  | Контроль\n");
        printf("--------+------------+------------+------------+---------------------------\n");
    }

    while ((status = read_value(f, &x)) != 0)
    {
        if (status == 1 && f == stdin && x == INPUT_END)
        {
            if (finish_input_line(f) == -1)
            {
                fprintf(stderr, "Ошибка: после -1 не должно быть других значений.\n");
                result = PROCESS_ERROR;
            }
            break;
        }
        total++;
        if (status == -1)
        {
            fprintf(stderr, "Ошибка чтения числа: запись %d.\n", total);
            errors++;
            result = PROCESS_ERROR;
            break;
        }
        if (x < X_MIN || x > X_MAX)
        {
            fprintf(stderr, "Запись %d: значение %.2f вне диапазона, пропущено.\n", total, x);
            errors++;
            result = PROCESS_ERROR;
            continue;
        }
        if (compute_q(x, &q) == -1)
        {
            fprintf(stderr, "Ошибка расчёта Q.\n");
            errors++;
            result = PROCESS_ERROR;
            break;
        }
        state = check_state(q, q0, dq_max);
        signal = SIGNAL_NONE;
        if (processed != 0)
            signal = check_signal(q_prev, q, dq_max);

        if (state == STATE_ERROR || signal == SIGNAL_ERROR)
        {
            fprintf(stderr, "Ошибка расчёта состояния.\n");
            errors++;
            result = PROCESS_ERROR;
            break;
        }

        if (mode == MODE_STATISTICS && count < STATISTICS_LIMIT)
        {
            q_values[count] = q;
            count++;
        }
        processed++;
        q_prev = q;
        if (state == STATE_DEVIATION)
            deviations++;
        if (signal == SIGNAL_CHANGE)
            signals++;

        if (mode != MODE_CONTROL && write_record(stdout, total, x, q, state, signal) == -1)
        {
            fprintf(stderr, "Ошибка вывода записи.\n");
            errors++;
            result = PROCESS_ERROR;
            break;
        }
    }

    if (total == 0)
    {
        if (result == PROCESS_ERROR)
            return PROCESS_ERROR;
        fprintf(stderr, "Поток пуст: записи не найдены.\n");
        return PROCESS_EMPTY;
    }

    printf("\nВсего записей: %d, обработано: %d, ошибок: %d, "
        "отклонений: %d, сигналов: %d.\n",
        total, processed, errors, deviations, signals);

    if (mode == MODE_STATISTICS)
    {
        if (result == PROCESS_ERROR || processed == 0)
        {
            fprintf(stderr, "Нет данных для статистики: обработка содержит ошибки или нет измерений.\n");
            return PROCESS_ERROR;
        }
        stats = compute_statistics(q_values, count, q0);
        printf("\n--- Статистика Q ---\n");
        printf("Проанализировано значений: %d\n", stats.analyzed);
        printf("Число значений Q ниже Q0: %d\n", stats.count_below);
        printf("Среднее абсолютное отклонение от Q0: %.4f\n", stats.avg_dev);
    }
    return result;
}

/** Открывает файл fname, обрабатывает его с заданными настройками и режимом.
   Закрывает файл с проверкой. Возвращает PROCESS_OK, PROCESS_EMPTY или PROCESS_ERROR. */
int process_file(const char* fname, double q0, double dq_max, int mode)
{
    FILE* f;
    int result;

    if ((f = fopen(fname, "r")) == NULL)
    {
        fprintf(stderr, "Ошибка открытия файла для чтения.\n");
        return PROCESS_ERROR;
    }

    printf("\n--- Обработка файла %s ---\n", fname);
    result = process_stream(f, q0, dq_max, mode);

    if (fclose(f) != 0)
    {
        fprintf(stderr, "Ошибка закрытия файла.\n");
        return PROCESS_ERROR;
    }
    return result;
}
