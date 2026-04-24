#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h> 
#include <limits.h>


// Preprocessor macros run before compilation
#define CHARSET "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
#define CHARSET_LEN 62
#define MAX_KEY_LENGTH 512


int str_to_num(char *number_str, long *res) {
    if (number_str == NULL || number_str[0] == '\0') return -1;

    *res = 0;

    for (int i = 0; number_str[i] != '\0'; i++) {
        // 48 is ASCII 0, 57 ASCII 9. Could also just use < '0', > '9'..
        if (number_str[i] < 48 || number_str[i] > 57) return -1;
        // Check for an overflow before it happens. This rearranges but avoids actually doing the calc
        if(*res > (LONG_MAX - (number_str[i] - 48)) / 10) return -1;
        *res = *res * 10 + (number_str[i] - 48);
    }

    return 0;
}


int generate(char *key, size_t n) {
    if (!key || n == 0) return -1;

    int file_descriptor = open("/dev/urandom", O_RDONLY);

    if (file_descriptor < 0) return -1;  // In case it fails
    
    unsigned char random_bytes[n];  // Everything is a number. This is just a small int
    ssize_t bytes_read = read(file_descriptor, random_bytes, n);
    
    close(file_descriptor);

    // Casting bytest_read to size_t so we can compare with n (same type)
    if (bytes_read < 0 || (size_t)bytes_read != n) return -1;

    for (size_t i = 0; i < n; i++) {
        int idx = random_bytes[i] % CHARSET_LEN;
        key[i] = CHARSET[idx];
    }

    key[n] = '\0';

    return 0;
}


int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Error: Expected 1 argument but got %d", argc-1);
        return -1;
    }
    
    long x;
    if (str_to_num(argv[1], &x) != 0) {
        printf("Error: Invalid number string: %s\n", argv[1]);
        return 1;
    }

    if (x <= 0 || x > MAX_KEY_LENGTH) {
        printf("Error: Length must be between 1 and %d\n", MAX_KEY_LENGTH);
        return 1;
    }

    char *key = malloc(x + 1);
    if (!key) {
        printf("Error: Failed to allocate memory\n");
        return 1;
    }

    if (generate(key, x) != 0) {
        printf("Error: Failed to generate key\n");
        free(key);
        return 1;
    }

    printf("%s\n", key);
    free(key);
    return 0;
}
