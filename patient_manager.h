#ifndef PATIENT_MANAGER_H
#define PATIENT_MANAGER_H

typedef struct {
    int id;
    int burst;
    int arrival;
    int start;
    int end;
    int waiting;
    int turnaround;
    struct Patient* next; 
} Patient;

void add_finished_patient(Patient p);
Patient* get_finished_list();

#endif
