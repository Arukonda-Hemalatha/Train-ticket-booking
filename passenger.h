#ifndef PASSENGER_H
#define PASSENGER_H
#define NAME_LEN 60
typedef struct Passenger {
    char username[50];
    int train_number;
    char journey_date[11]; /* YYYY-MM-DD */
    int seat_number;
    char name[NAME_LEN];
    int age;
    char gender[10];
    struct Passenger *next;
} Passenger;
#endif
