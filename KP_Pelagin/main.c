#include <stdio.h>
#include "calculations.h"
#include "file_processing.h"

/* Управляет меню, настройками контроля, источником и режимом обработки.
   Возвращает 0 при обычном завершении, -1 при неустранимой ошибке потока. */
int main(void)
{
    double q0 = Q0, dq_max = DQ_MAX;
    double choice;
    int status, mode = MODE_NORMAL;
    char fname[FILE_NAME_SIZE];

    printf("==================================================\n");
    printf("  Мониторинг реактора: концентрация CO2 (вариант 31)\n");
    printf("==================================================\n");
    printf("Диапазон X: %.0f..%.0f %%. Базовое Q0 = %.2f, допуск dQmax = %.2f.\n",
        X_MIN, X_MAX, q0, dq_max);

    while (1)
    {
        printf("\n==================================================\n");
        printf("                   МЕНЮ ПРОГРАММЫ\n");
        printf("==================================================\n");
        printf("1 - Обработать файл co2_data.txt\n");
        printf("2 - Изменить настройки параметров контроля\n");
        printf("3 - Выход из программы\n");
        printf("4 - Обработать измерения из стандартного потока ввода\n");
        printf("5 - Выбрать режим обработки\n");
        printf("6 - Обработать другой файл\n");
        printf("Q0 = %.2f, dQmax = %.2f, режим: %d\n", q0, dq_max, mode);
        printf("==================================================\n");
        printf("Ваш выбор: ");

        status = read_menu_value(stdin, &choice);
        if (status == 0)
            return 0;
        if (status == -1)
        {
            fprintf(stderr, "Ошибка ввода числа.\n");
            if (ferror(stdin))
                return -1;
            continue;
        }
        if (choice != 1 && choice != 2 && choice != 3 && choice != 4 && choice != 5 && choice != 6)
        {
            fprintf(stderr, "Ошибка ввода: необходимо ввести число от 1 до 6.\n");
            continue;
        }

        switch ((int)choice)
        {
        case 1:
            if (process_file(DEFAULT_FILE, q0, dq_max, mode) == -1)
                fprintf(stderr, "Обработка завершена с ошибками.\n");
            break;
        case 2:
            printf("\n--- Настройки ---\n");
            printf("1 - Изменить Q0 (%.2f)\n", q0);
            printf("2 - Изменить dQmax (%.2f)\n", dq_max);
            printf("3 - Восстановить исходные значения\n");
            printf("0 - Назад\n");
            printf("Ваш выбор: ");

            status = read_menu_value(stdin, &choice);
            if (status != 1)
            {
                if (status == -1)
                    fprintf(stderr, "Ошибка ввода числа.\n");
                break;
            }
            if (choice != 0 && choice != 1 && choice != 2 && choice != 3)
            {
                fprintf(stderr, "Ошибка ввода. Настройки не изменены.\n");
                break;
            }
            if (choice == 0)
                break;
            if (choice == 3)
            {
                q0 = Q0;
                dq_max = DQ_MAX;
            }
            else
            {
                double value;

                if (choice == 1)
                    printf("Введите новое Q0: ");
                else
                    printf("Введите новое dQmax: ");

                status = read_menu_value(stdin, &value);
                if (status != 1)
                {
                    if (status == -1)
                        fprintf(stderr, "Ошибка ввода числа.\n");
                    break;
                }
                if (value < 0)
                {
                    fprintf(stderr, "Ошибка ввода. Настройки не изменены.\n");
                    break;
                }
                if (choice == 1)
                    q0 = value;
                else
                    dq_max = value;
            }
            printf("Настройки успешно применены. Q0 = %.2f, dQmax = %.2f.\n", q0, dq_max);
            break;
        case 3:
            printf("\nПрограмма завершена.\n");
            return 0;
        case 4:
            printf("\n--- Обработка стандартного потока ввода ---\n");
            printf("Введите значения X через пробел или с новой строки.\n");
            printf("Для окончания ввода и возврата в меню введите -1 и нажмите Enter.\n");
            if (process_stream(stdin, q0, dq_max, mode) == -1)
                fprintf(stderr, "Обработка завершена с ошибками.\n");
            if (feof(stdin) && !ferror(stdin))
                clearerr(stdin);
            break;
        case 5:
            printf("\n--- Режим обработки ---\n");
            printf("1 - Обычный: вывод каждой записи и итогов\n");
            printf("2 - Только контроль: без вывода отдельных записей\n");
            printf("3 - Со статистикой: записи, итоги и статистика Q\n");
            printf("0 - Назад\n");
            printf("Ваш выбор: ");
            status = read_menu_value(stdin, &choice);
            if (status != 1)
            {
                if (status == -1)
                    fprintf(stderr, "Ошибка ввода числа.\n");
                break;
            }
            if (choice == 0)
                break;
            if (choice != 1 && choice != 2 && choice != 3)
            {
                fprintf(stderr, "Ошибка ввода. Режим не изменён.\n");
                break;
            }
            mode = (int)choice;
            break;
        case 6:
            printf("Введите имя файла или путь без пробелов: ");
            status = read_filename(stdin, fname);
            if (status != 1)
            {
                if (status == -1)
                    fprintf(stderr, "Ошибка ввода имени файла.\n");
                break;
            }
            if (process_file(fname, q0, dq_max, mode) == -1)
                fprintf(stderr, "Обработка завершена с ошибками.\n");
            break;
        }
    }
}
