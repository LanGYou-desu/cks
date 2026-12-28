#include "allfunc.h"

unsigned char rotate_left(unsigned char byte, int n)
{
    return (unsigned char)((byte << n) | (byte >> (8 - n)));
}

unsigned char rotate_right(unsigned char byte, int n)
{
    return (unsigned char)((byte >> n) | (byte << (8 - n)));
}

void encrypt_string(unsigned char *str, unsigned char key)
{
    int i;
    int len = (int)strlen((char *)str);
    for (i = 0; i < len; i++)
    {
        str[i] = rotate_left(str[i], 3);
        str[i] ^= key;
    }
}

void decrypt_string(unsigned char *str, unsigned char key)
{
    int i;
    int len = (int)strlen((char *)str);
    for (i = 0; i < len; i++)
    {
        str[i] ^= key;
        str[i] = rotate_right(str[i], 3);
    }
}

/* 安全的十六进制密文编码：完全避免 \0、\n、空格或 DOS EOF(0x1A) 破坏文件 */
void encrypt_to_hex(const char *plain, char *hex_out, unsigned char key)
{
    static const char hex_chars[17] = "0123456789ABCDEF";
    int i = 0, j = 0;
    unsigned char b;
    while (plain[i] != '\0' && i < 19)
    {
        b = rotate_left((unsigned char)plain[i], 3) ^ key;
        hex_out[j++] = hex_chars[(b >> 4) & 0x0F];
        hex_out[j++] = hex_chars[b & 0x0F];
        i++;
    }
    hex_out[j] = '\0';
}

int save_user(USER temp)
{
    char enc_hex[48];
    FILE *fp;

    if (repeat_user("user\\user.dat", temp.account) == 0)
    {
        return -2; /* 用户已存在 */
    }

    fp = fopen("user\\user.dat", "a");
    if (fp == NULL)
    {
        return -1;
    }
    encrypt_to_hex(temp.password, enc_hex, 0xA5);
    fprintf(fp, "%s %s\n", temp.account, enc_hex);
    fclose(fp);
    return 0;
}

int Check_info(const char *filename, char *account, char *password)
{
    char line[96];
    char file_acc[32];
    char file_pwd[64];
    char expected_hex[48];
    FILE *fp;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return -1;
    }

    encrypt_to_hex(password, expected_hex, 0xA5);

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%31s %63s", file_acc, file_pwd) == 2)
        {
            if (strcmp(file_acc, account) == 0 && strcmp(file_pwd, expected_hex) == 0)
            {
                fclose(fp);
                return 0;
            }
        }
    }

    fclose(fp);
    return -1;
}

int repeat_user(const char *filename, char *account)
{
    char line[96];
    char file_acc[32];
    FILE *fp;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return 1;
    }
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%31s", file_acc) == 1)
        {
            if (strcmp(file_acc, account) == 0)
            {
                fclose(fp);
                return 0;
            }
        }
    }
    fclose(fp);
    return 1;
}
