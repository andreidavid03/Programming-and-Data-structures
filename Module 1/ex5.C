#include <stdio.h>

int main() {
    char lang;
    scanf(" %c", &lang); // Space before %c to skip whitespace

    switch (lang) {
        case 's':
        case 'S':
            printf("hej\n");
            break;
        case 'e':
        case 'E':
            printf("hello\n");
            break;
        case 'g':
        case 'G':
            printf("hallo\n");
            break;
        default:
            printf("Invalid input\n");
    }
    return 0;
}