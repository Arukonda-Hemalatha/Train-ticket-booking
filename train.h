#ifndef TRAIN_H
#define TRAIN_H
typedef struct {
    int number;
    char name[60];
    char source[40];
    char destination[40];
    int total_seats;
} Train;
void seed_trains_if_empty(void);
void show_trains(void);
int get_train(int number, Train *out);
#endif
