#include <stdio.h>
#include <string.h>

int main() {
    char str[101];
    int count = 0;

    fgets(str, sizeof(str), stdin);

    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }

    for (int i = 0; str[i] != '\0' && str[i + 1] != '\0'; i++) {
        if (str[i] == 'a' && str[i + 1] == 'b') {
            count++;
        }
    }

    printf("%d\n", count);
    return 0;
}