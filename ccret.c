#include <stdio.h>


int strToNum(char *numberStr, int *res) {
    if (numberStr == NULL || numberStr[0] == '\0') {
        return -1;
    }

    *res = 0;

    for (int i = 0; numberStr[i] != '\0'; i++) {
        if (numberStr[i] >= 48 && numberStr[i] <= 57) {
            // 48 is ASCII 0, 57 ASCII 9. Could also just use >= '0' <='9'..
            *res = *res * 10 + (numberStr[i] - 48);
        }
        else {
            return -1;
        }
    }

    return 0;
}


int main(int argc, char* argv[])
{
    if (argc != 2) {
        printf("Error: Expected 1 argument but got %d", argc-1);
        return -1;
    }
    
    // Parse the string.
    //   todo: make sure input is not a huge int
    int x;
    if (strToNum(argv[1], &x) != 0) {
        printf("Error: Invalid number string: %s\n", argv[1]);
    } else {
        printf("%d\n", x);
    }

    return 0;
}

