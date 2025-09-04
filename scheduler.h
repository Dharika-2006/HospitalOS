#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "patient_manager.h"

// Patient thread function
void* patient_thread(void* arg);

// Admin functions
void print_gantt_chart();
void print_metrics();

#endif
