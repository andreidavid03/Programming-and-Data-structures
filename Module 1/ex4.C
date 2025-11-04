#include <stdio.h>

int main() {
    double gross, net;
    const double threshold = 204000.0;
    const double low = 0.3;
    const double high = 0.5;

    scanf("%lf", &gross);
    if (gross <= threshold) {
        net = gross - (gross * low);
    } else {
        net = gross - (threshold * low + (gross - threshold) * high);
    }

    printf("%.1f\n", net);
    return 0;
}