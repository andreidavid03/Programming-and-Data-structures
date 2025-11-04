#include <stdio.h>

int main() {
    int n, sum = 0, i = 1;
    scanf("%d", &n);

    while (sum <= n) {
        sum += i;
        i++;
    }

    printf("%d %d\n", sum, i - 1);
    return 0;
}