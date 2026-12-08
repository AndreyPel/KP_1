#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H

#include <stdio.h>

#define DEFAULT_FILE "co2_data.txt"

int read_value(FILE* f, double* x);
int print_record(int num, double x, double q, int state, int signal);
int process_stream(FILE* f, double q0, double dq_max);
int process_file(const char* fname, double q0, double dq_max);

#endif

