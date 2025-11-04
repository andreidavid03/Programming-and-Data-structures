#include <stdio.h>
#include <math.h>

int main() {
    int n;
    double nums[100], sum = 0.0, mean, sq_sum = 0.0, stddev;

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%lf", &nums[i]);
        sum += nums[i];
    }

    mean = sum / n;

    for (int i = 0; i < n; i++) {
        sq_sum += (nums[i] - mean) * (nums[i] - mean);
    }

    stddev = sqrt(sq_sum / (n - 1));
    printf("%f\n", stddev);

    return 0;
}