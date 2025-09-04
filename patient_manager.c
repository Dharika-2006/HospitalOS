#include <stdlib.h>
#include "patient_manager.h"

static Patient* finished_head = NULL;

void add_finished_patient(Patient p) {
    Patient* new_p = (Patient*)malloc(sizeof(Patient));
    *new_p = p;
    new_p->waiting = p.start - p.arrival;
    new_p->turnaround = p.end - p.arrival;
    new_p->next = NULL;

    if (!finished_head) {
        finished_head = new_p;
    } else {
        Patient* temp = finished_head;
        while (temp->next) temp = temp->next;
        temp->next = new_p;
    }
}

Patient* get_finished_list() {
    return finished_head;
}
