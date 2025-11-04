#include <stdio.h>
#include <math.h>

void calc(float param1, float param2, char op) {
	float result;
	switch (op) {
		case '+':
			result = param1 + param2;
			printf("%.8g\n", result);
			break;
		case '-':
			result = param1 - param2;
			printf("%.8g\n", result);
			break;
		case '*':
			result = param1 * param2;
			printf("%.8g\n", result);
			break;
		case '/':
			if (param2 == 0) {
				printf("NaN\n");
			} else {
				result = param1 / param2;
				printf("%.8g\n", result);
			}
			break;
		case '^':
			result = powf(param1, param2);
			printf("%.8g\n", result);
			break;
		default:
			printf("Invalid operator\n");
	}
}

int main() {
	float a, b;
	char op;
	if (scanf("%f %c %f", &a, &op, &b) == 3) {
		calc(a, b, op);
	} else {
		printf("Invalid input\n");
	}
	return 0;
}
