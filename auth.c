#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "auth.h"

#define LOGIN_FILE "data/usr_logins.txt"

static int username_exists(const char *name) {
    FILE *fp = fopen(LOGIN_FILE, "r");
    char u[USERNAME_LEN], p[PASSWORD_LEN];
    if (!fp) return 0;
    while (fscanf(fp, "%49s %99s", u, p) == 2) {
        if (strcmp(u, name) == 0) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

static int valid_password(const char *p) {
    int upper=0, lower=0, digit=0, special=0;
    if (strlen(p) < 8) return 0;
    for (size_t i=0; p[i]; ++i) {
        unsigned char c=(unsigned char)p[i];
        if (isupper(c)) upper=1;
        else if (islower(c)) lower=1;
        else if (isdigit(c)) digit=1;
        else special=1;
    }
    return upper && lower && digit && special;
}

void ensure_data_files(void) {
    FILE *fp;
    fp=fopen("data/usr_logins.txt","a"); if(fp) fclose(fp);
    fp=fopen("data/trains_info.txt","a"); if(fp) fclose(fp);
    fp=fopen("data/passengers_info.txt","a"); if(fp) fclose(fp);
}

void signup_user(void) {
    char name[USERNAME_LEN], pass[PASSWORD_LEN];
    int attempts=0;
    printf("Choose username (no spaces): ");
    if (scanf("%49s", name)!=1) return;
    while (username_exists(name)) {
        printf("Username already exists. Enter another username: ");
        if (scanf("%49s", name)!=1) return;
    }
    while (attempts < 5) {
        printf("Create password (min 8 chars; uppercase, lowercase, number, special): ");
        if (scanf("%99s", pass)!=1) return;
        if (valid_password(pass)) break;
        attempts++;
        printf("Invalid password. Attempts remaining: %d\n", 5-attempts);
    }
    if (attempts == 5) {
        puts("TIME OUT. Please try signing up again.");
        return;
    }
    FILE *fp=fopen(LOGIN_FILE,"a");
    if (!fp) { puts("Unable to save user."); return; }
    fprintf(fp,"%s %s\n",name,pass);
    fclose(fp);
    puts("Sign-up successful. Please sign in.");
}

int signin_user(char *username, size_t size) {
    char name[USERNAME_LEN], pass[PASSWORD_LEN];
    int attempts;
    for (attempts=0; attempts<3; ++attempts) {
        printf("Username: ");
        if (scanf("%49s",name)!=1) return 0;
        printf("Password: ");
        if (scanf("%99s",pass)!=1) return 0;
        FILE *fp=fopen(LOGIN_FILE,"r");
        char u[USERNAME_LEN], p[PASSWORD_LEN];
        int found=0;
        if (fp) {
            while (fscanf(fp,"%49s %99s",u,p)==2) {
                if (!strcmp(name,u) && !strcmp(pass,p)) { found=1; break; }
            }
            fclose(fp);
        }
        if (found) {
            snprintf(username,size,"%s",name);
            printf("Welcome, %s!\n",name);
            return 1;
        }
        printf("Incorrect login details. Attempts remaining: %d\n",2-attempts);
    }
    puts("You have reached maximum attempts. Please wait 5 minutes before trying again.");
    return 0;
}
