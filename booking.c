#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "booking.h"
#include "train.h"
#include "passenger.h"

#define PASSENGER_FILE "data/passengers_info.txt"

static void trim_newline(char *s) { s[strcspn(s,"\n")]='\0'; }

static int valid_journey_date(const char *date) {
    int y,m,d;
    struct tm input={0}, today={0};
    time_t now=time(NULL);
    struct tm *lt=localtime(&now);
    if (sscanf(date,"%4d-%2d-%2d",&y,&m,&d)!=3) return 0;
    input.tm_year=y-1900; input.tm_mon=m-1; input.tm_mday=d; input.tm_hour=12;
    today=*lt; today.tm_hour=12; today.tm_min=0; today.tm_sec=0;
    time_t a=mktime(&today), b=mktime(&input);
    if (a==(time_t)-1 || b==(time_t)-1) return 0;
    double days=difftime(b,a)/86400.0;
    return days>=0 && days<=3 && input.tm_mon==m-1 && input.tm_mday==d;
}

static int seat_taken(int train, const char *date, int seat) {
    FILE *fp=fopen(PASSENGER_FILE,"r");
    char line[512], user[50], jdate[11], name[60], gender[10];
    int tr, sn, age;
    if (!fp) return 0;
    while (fgets(line,sizeof(line),fp)) {
        if (sscanf(line,"%49[^|]|%d|%10[^|]|%d|%59[^|]|%d|%9[^\n]",
                   user,&tr,jdate,&sn,name,&age,gender)==7 &&
            tr==train && sn==seat && !strcmp(jdate,date)) { fclose(fp); return 1; }
    }
    fclose(fp); return 0;
}

static int next_seat(int train, const char *date, int total) {
    for (int i=1;i<=total;i++) if (!seat_taken(train,date,i)) return i;
    return 0;
}

void reserve_ticket(const char *username) {
    int train_no,count,booked=0;
    char date[32];
    Train t;
    printf("Enter train number: ");
    if (scanf("%d",&train_no)!=1) return;
    if (!get_train(train_no,&t)) { puts("Train not found."); return; }
    printf("Journey date (YYYY-MM-DD; today to next 3 days): ");
    if (scanf("%31s",date)!=1 || !valid_journey_date(date)) {
        puts("Invalid date. Booking is allowed only for today and the next 3 days."); return;
    }
    printf("Number of passengers: ");
    if (scanf("%d",&count)!=1 || count<=0 || count>100) { puts("Invalid passenger count."); return; }

    for (int i=0;i<count;i++) {
        int seat=next_seat(train_no,date,t.total_seats);
        char name[NAME_LEN], gender[10];
        int age;
        if (!seat) {
            printf("Only %d seat(s) booked. No seats available for remaining passengers.\n",booked);
            break;
        }
        printf("\nPassenger %d name (use_underscore_for_spaces): ",i+1);
        if (scanf("%59s",name)!=1) break;
        printf("Age: ");
        if (scanf("%d",&age)!=1 || age<1 || age>120) { puts("Invalid age."); break; }
        printf("Gender (Male/Female/Other): ");
        if (scanf("%9s",gender)!=1) break;
        FILE *fp=fopen(PASSENGER_FILE,"a");
        if (!fp) { puts("Could not save booking."); return; }
        fprintf(fp,"%s|%d|%s|%d|%s|%d|%s\n",username,train_no,date,seat,name,age,gender);
        fclose(fp);
        printf("Booking confirmed. Seat number: %d\n",seat);
        booked++;
    }
    printf("Total seats booked: %d\n",booked);
}

void booking_details(const char *username) {
    int train_no, seat, found=0;
    char date[32], line[512], user[50], jdate[11], name[60], gender[10];
    int tr,sn,age;
    printf("Train number: "); if(scanf("%d",&train_no)!=1) return;
    printf("Journey date (YYYY-MM-DD): "); if(scanf("%31s",date)!=1) return;
    printf("Seat number to view (0 for all your seats): "); if(scanf("%d",&seat)!=1) return;
    FILE *fp=fopen(PASSENGER_FILE,"r");
    if (!fp) { puts("No bookings found."); return; }
    puts("\nBOOKING DETAILS");
    while(fgets(line,sizeof(line),fp)) {
        if(sscanf(line,"%49[^|]|%d|%10[^|]|%d|%59[^|]|%d|%9[^\n]",
                  user,&tr,jdate,&sn,name,&age,gender)==7 &&
           !strcmp(user,username) && tr==train_no && !strcmp(jdate,date) &&
           (seat==0 || seat==sn)) {
            printf("Seat %d | %s | Age %d | %s\n",sn,name,age,gender); found=1;
        }
    }
    fclose(fp);
    if(!found) puts("No matching booking found.");
}

/* Rewrite the file without the selected user's cancelled seat records. */
void cancel_ticket(const char *username) {
    int train_no, seat, removed=0;
    char date[32], line[512], user[50], jdate[11], name[60], gender[10];
    int tr,sn,age;
    printf("Train number: "); if(scanf("%d",&train_no)!=1) return;
    printf("Journey date (YYYY-MM-DD): "); if(scanf("%31s",date)!=1) return;
    printf("Seat number to cancel: "); if(scanf("%d",&seat)!=1) return;

    FILE *in=fopen(PASSENGER_FILE,"r");
    if(!in) { puts("No bookings found."); return; }
    FILE *out=fopen("data/passengers_tmp.txt","w");
    if(!out) { fclose(in); puts("Unable to update booking file."); return; }
    while(fgets(line,sizeof(line),in)) {
        int parsed=sscanf(line,"%49[^|]|%d|%10[^|]|%d|%59[^|]|%d|%9[^\n]",
                          user,&tr,jdate,&sn,name,&age,gender);
        if(parsed==7 && !strcmp(user,username) && tr==train_no &&
           !strcmp(jdate,date) && sn==seat) { removed++; continue; }
        fputs(line,out);
    }
    fclose(in); fclose(out);
    remove(PASSENGER_FILE);
    rename("data/passengers_tmp.txt",PASSENGER_FILE);
    if(removed) puts("Ticket cancelled. Seat availability updated.");
    else puts("No matching ticket found for your account.");
}
