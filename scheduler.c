#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include "scheduler.h"
#include "patient_manager.h"
#include "logger.h"

extern int simulation_start;

#define NUM_DOCTORS 2

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t doctor_free = PTHREAD_COND_INITIALIZER;
int free_doctors = NUM_DOCTORS;   // number of available doctors

// Each patient thread
void* patient_thread(void* arg) {
    Patient* p = (Patient*)arg;
    char msg[100];

    // log arrival
    sprintf(msg, "Patient %d arrived (treatment %d sec)", p->id, p->burst);
    log_event(msg);

    pthread_mutex_lock(&lock);

    // wait until a doctor is free
    while (free_doctors == 0) {
        pthread_cond_wait(&doctor_free, &lock);
    }
    free_doctors--;  // occupy doctor
    pthread_mutex_unlock(&lock);

    // treatment starts
    p->start = (int)time(NULL) - simulation_start;
    sprintf(msg, "Patient %d started treatment (%d sec)", p->id, p->burst);
    log_event(msg);

    sleep(p->burst);

    // treatment ends
    p->end = (int)time(NULL) - simulation_start;
    sprintf(msg, "Patient %d finished treatment", p->id);
    log_event(msg);

    add_finished_patient(*p);

    pthread_mutex_lock(&lock);
    free_doctors++;                  // release doctor
    pthread_cond_signal(&doctor_free);
    pthread_mutex_unlock(&lock);

    free(p);   // cleanup patient
    return NULL;
}

// Print Gantt chart
void print_gantt_chart() {
    printf("\n========== Gantt Chart ==========\n");
    Patient* curr = get_finished_list();
    while (curr) {
        printf("P%d: Arr %d | Start %d | End %d\n",
               curr->id, curr->arrival, curr->start, curr->end);
        curr = curr->next;
    }
    printf("=================================\n");
}

// Print metrics
void print_metrics() {
    printf("\n========== Scheduling Metrics ==========\n");
    printf("Patient | Arrival | Start | End | Waiting | Turnaround\n");
    printf("-------------------------------------------------------\n");

    Patient* curr = get_finished_list();
    while (curr) {
        printf("P%-6d | %7d | %5d | %3d | %7d | %10d\n",
               curr->id,
               curr->arrival,
               curr->start,
               curr->end,
               curr->waiting,
               curr->turnaround);
        curr = curr->next;
    }
    printf("-------------------------------------------------------\n");
}
