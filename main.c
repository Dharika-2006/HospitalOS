#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include "patient_manager.h"
#include "scheduler.h"
#include "logger.h"

int simulation_start;

int main() {
    srand(time(NULL));
    simulation_start = (int)time(NULL);

    log_event("Hospital OS Simulation Started");

    // Random patient generation
    int n = rand() % 6 + 5; // 5–10 patients
    printf("Randomly generating %d patients...\n", n);

    pthread_t patient_threads[n];

    for (int i = 0; i < n; i++) {
        Patient* p = (Patient*)malloc(sizeof(Patient));
        p->id = i + 1;
        p->burst = rand() % 6 + 2;   // 2–7 sec
        p->arrival = (int)time(NULL) - simulation_start;
        p->start = -1;
        p->end = -1;

        pthread_create(&patient_threads[i], NULL, patient_thread, p);
        sleep(1 + rand() % 2); // random gap 1–2 sec
    }

    for (int i = 0; i < n; i++) {
        pthread_join(patient_threads[i], NULL);
    }

    // admin password
    char pass[20];
    printf("\nEnter admin password to view Gantt Chart & Metrics: ");
    scanf("%s", pass);

    if (strcmp(pass, "admin123") == 0) {
        print_gantt_chart();
        print_metrics();
    } else {
        printf("Access Denied.\n");
    }

    log_event("Hospital OS Simulation Ended");
    return 0;
}
