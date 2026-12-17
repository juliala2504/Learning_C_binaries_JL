#ifndef OUTPUT_H
#define OUTPUT_H

#include "reader.h"

// the .h file is the description of the functions, the .c file is the implementation of the functions
// so main.c can call it without knowing the implementation


// Writes for each star / binary system one line in the file path
// Rows: m1, m2m m_total, m_obs, diff
int write_comparison(const char *path, const Cluster *cluster);

#endif

