#include <stdio.h>

// Function to find the maximum value and its index
double* findMax(double arr[], int len, int *index) {
    // Assume the first element is the maximum
    double *maxPtr = &arr[0];
    *index = 0;

    // Loop through the array
    for (int i = 1; i < len; i++) {
        if (arr[i] > *maxPtr) {
            maxPtr = &arr[i];   // Update pointer to new max
            *index = i;         // Save index of new max
        }
    }

    return maxPtr; // Return pointer to max value
}

int main() {
    //Test cases for the function
    double arr[10] = {1.0, 3.0, 5.5, 7.5, 3.5, 8.0, 10.0, 50.0, 3.3, 4.5};
    int len = 10;
    int maxIndex;

    // Calling the max value function
    double *maxValue = findMax(arr, len, &maxIndex);

    // Display results at the console 
    printf("Len: %d\n", len);
    printf("max[%d] = %.1f\n", maxIndex, *maxValue);

    return 0;
}
