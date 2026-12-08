#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H

#include <stdio.h>

#define DEFAULT_FILE "co2_data.txt"
#define MODE_NORMAL 1
#define MODE_CONTROL 2
#define MODE_STATISTICS 3

int read_value(FILE* f, double* x);
int process_record(double x, double q0, double dq_max, double q_prev, int have_prev, double* q, int* state, int* signal);
int print_record(int num, double x, double q, int state, int signal);
int process_stream(FILE* f, double q0, double dq_max, int mode);
int process_file(const char* fname, double q0, double dq_max, int mode);

#endif
