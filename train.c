#include <stdio.h>
#include <string.h>
#include "train.h"
#define TRAIN_FILE "data/trains_info.txt"

void seed_trains_if_empty(void) {
    FILE *fp=fopen(TRAIN_FILE,"r");
    int ch, empty=1;
    if (fp) { ch=fgetc(fp); if(ch!=EOF) empty=0; fclose(fp); }
    if (!empty) return;
    fp=fopen(TRAIN_FILE,"w");
    if (!fp) return;
    fprintf(fp,"12727|Godavari Express|Hyderabad|Visakhapatnam|5\n");
    fprintf(fp,"12760|Charminar Express|Hyderabad|Chennai|5\n");
    fprintf(fp,"17015|Visakha Express|Secunderabad|Bhubaneswar|5\n");
    fclose(fp);
}

void show_trains(void) {
    FILE *fp=fopen(TRAIN_FILE,"r");
    Train t;
    char line[256];
    puts("\nAVAILABLE TRAINS");
    puts("Number   Train Name              Source          Destination     Seats");
    if (!fp) { puts("No train data found."); return; }
    while (fgets(line,sizeof(line),fp)) {
        if (sscanf(line,"%d|%59[^|]|%39[^|]|%39[^|]|%d",
                   &t.number,t.name,t.source,t.destination,&t.total_seats)==5)
            printf("%-8d %-23s %-15s %-15s %d\n",t.number,t.name,t.source,t.destination,t.total_seats);
    }
    fclose(fp);
}

int get_train(int number, Train *out) {
    FILE *fp=fopen(TRAIN_FILE,"r");
    char line[256];
    if (!fp) return 0;
    while (fgets(line,sizeof(line),fp)) {
        Train t;
        if (sscanf(line,"%d|%59[^|]|%39[^|]|%39[^|]|%d",
                   &t.number,t.name,t.source,t.destination,&t.total_seats)==5 &&
            t.number==number) { *out=t; fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}
