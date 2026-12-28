#ifndef ENCRYPT_H
#define ENCRYPT_H

typedef struct user {
    char account[20];
    char password[20];
} USER;

unsigned char rotate_left(unsigned char byte, int n);
unsigned char rotate_right(unsigned char byte, int n);
void encrypt_string(unsigned char *str, unsigned char key);
void decrypt_string(unsigned char *str, unsigned char key);
void encrypt_to_hex(const char *plain, char *hex_out, unsigned char key);
int save_user(USER temp);
int Check_info(const char *filename, char *account, char *password);
int repeat_user(const char *filename, char *account);

#endif
