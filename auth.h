#ifndef AUTH_H
#define AUTH_H
#define USERNAME_LEN 50
#define PASSWORD_LEN 100
void ensure_data_files(void);
void signup_user(void);
int signin_user(char *username, size_t size);
#endif
