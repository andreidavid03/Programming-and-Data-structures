#include <stdio.h>
#include <string.h>

int main() {
    char str[101];
    fgets(str, sizeof(str), stdin);

    // Remove trailing newline if present
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            char c = str[i] - 3;
            if (c < 'A') {
                c += 26;
            }
            printf("%c", c);
        }
    }
    printf("\n");
    return 0;
}