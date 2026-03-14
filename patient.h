#ifndef PATIENT_H
#define PATIENT_H

typedef struct {
    int id;
    char *name;
    int age;
    char gender[16];
    char *contact;
    char *ailment;
    char *doctor;
} Patient;

#endif // PATIENT_H