#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H

#include <stdio.h>
#include "calculations.h"

#define DEFAULT_FILE "co2_data.txt"
#define MODE_NORMAL 1
#define MODE_CONTROL 2
#define MODE_STATISTICS 3
#define INPUT_END -1.0
#define FILE_NAME_SIZE 256

/** Чтение числа из f в x: 1 — успех, 0 — конец потока, -1 — ошибка. */
int read_value(FILE* f, double* x);
/** Проверяет и дочитывает текущую строку f: 0 — пробелы, -1 — ошибка. */
int finish_input_line(FILE* f);
/** Чтение одного числа меню из f: 1 — успех, 0 — EOF, -1 — ошибка. */
int read_menu_value(FILE* f, double* x);
/** Чтение имени файла в fname (FILE_NAME_SIZE байт): 1, 0 или -1. */
int read_filename(FILE* f, char* fname);
/** Вывод одной записи в out: 0 — успех, -1 — ошибка вывода. */
int write_record(FILE* out, int num, double x, double q,
    enum State state, enum Signal signal);
/** Обработка открытого потока в выбранном режиме: 0 или -1. */
int process_stream(FILE* f, double q0, double dq_max, int mode);
/** Открытие, обработка и закрытие файла: 0 или -1. */
int process_file(const char* fname, double q0, double dq_max, int mode);

#endif
