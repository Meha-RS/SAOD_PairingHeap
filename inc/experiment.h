#ifndef EXPERIMENT_H
#define EXPERIMENT_H

#include <time.h>
#include <math.h>
#include <sys/time.h>

#include "minheap.h"
#include "pairing_heap.h"

double wtime(void);
int getrand(int min, int max);
void run_experiment_1(void);
void run_experiment_2(void);

#endif