#include <stdio.h>
#include <math.h>

// Function prototype for the trapezoidal integral
float integral(float left, float right, int n, float (*f)(float));

// Functions to integrate
float f_sqrt(float x)   { return sqrtf(x); }
float f_ln(float x)     { return logf(x); }
float f_exp(float x)    { return expf(x); }
float f_square(float x) { return x * x; }
float f_cubic(float x)  { return x * x * x; }

int main() {
    float left, right;
    int n;

    //Prompts the user for Left limit, Right limit, and Number of Discretization Points
    printf("Enter Left Limit: ");
    scanf("%f", &left);

    printf("Enter Right Limit: ");
    scanf("%f", &right);

    printf("Enter Number of Discretization Points: ");
    scanf("%d", &n);

    // Compute and print results
    printf("\nsqrt = %f\n",   integral(left, right, n, f_sqrt));
    printf("ln = %f\n",       integral(left, right, n, f_ln));
    printf("exp = %f\n",      integral(left, right, n, f_exp));
    printf("square = %f\n",   integral(left, right, n, f_square));
    printf("cubic = %f\n",    integral(left, right, n, f_cubic));

    return 0;
}

// Function to compute the integral using trapezoidal rule
float integral(float left, float right, int n, float (*f)(float)) {
    if (n < 2) {
        printf("Error: Need at least 2 discretization points.\n");
        return 0;
    }

    float h = (right - left) / (n);  // step size corrected
    float sum = 0.0;
    float x;

    // Trapezoidal rule:
    // ∫ f(x) dx ≈ h * [ (f(x0) + f(xn))/2 + f(x1) + ... + f(xn-1) ]
    sum += (*f)(left) / 2.0f;   // first term
    for (int i = 1; i < n ; i++) {
        x = left + i * h;
        sum += (*f)(x);
    }
    sum += (*f)(right) / 2.0f;  // last term
    sum *= h;

    return sum;
}
