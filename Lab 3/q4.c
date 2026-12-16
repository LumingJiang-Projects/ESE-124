#include <stdio.h>

int main() {
//Declares variables
    int n;
    int count = 0;
    float num;
    float first, second, third;
    float largest;
    int largest_unchanged_count = 0;

   // Prompts user for n and validates that n >=3
    printf("Input n, the largest unchanged number >= 3: ");
    scanf("%d", &n);
    while (n < 3) {
        printf("Invalid input. Please enter n >= 3: ");
        scanf("%d", &n);
    }

//Prompts the User to enter a decimal value and updates the count, smallest, second smallest, third smallest, and larges
    while (1) {
        printf("Enter a decimal number:\n");
        scanf("%f", &num);
        count++;

        if (count == 1) {
//Second , third , and largest will equal the first input
            first = second = third = largest = num;
            largest_unchanged_count = 0;

        } else if (count == 2) {

// Arrange first and second smallest based on user input
            if (num < first) {
                second = first;
                first = num;
            } else {
                second = num;
            }
            third = second;

// Update largest and unchanged count
            if (num > largest) {
                largest = num;
                largest_unchanged_count = 0;
            } else if (num == largest) {
                largest_unchanged_count++;
            }

        } else if (count == 3) {
// Sort the first, second, third smallest based on user input
//Create an array so we can sort the numbers
            float arr[3] = {first, second, num};
            for (int i = 0; i < 3; i++) {
                for (int j = i + 1; j < 3; j++) {
                    if (arr[j] < arr[i]) {
                        float temp = arr[i];
                        arr[i] = arr[j];
                        arr[j] = temp;
                    }
                }
            }
            first = arr[0];
            second = arr[1];
            third = arr[2];

// Update largest and count based on user input
            if (num > largest) {
                largest = num;
                largest_unchanged_count = 0;
            } else if (num == largest) {
                largest_unchanged_count++;
            }

        } else {

// Update largest and count based on user input
            if (num > largest) {
                largest = num;
                largest_unchanged_count = 0;
            } else if (num == largest) {
                largest_unchanged_count++;
            }

// Update smallest three and sorts them based on user input
            if (num < first) {
                third = second;
                second = first;
                first = num;
            } else if (num < second) {
                third = second;
                second = num;
            } else if (num < third) {
                third = num;
            }
        }

        // Print this dialogue everytime a new input is entered
        printf("Count: %d - Smallest: %.2f - second_smallest: %.2f - third_smallest: %.2f - Largest: %.2f\n",
               count, first, second, third, largest);

        // Exit condition if the largest unchanged count is unchanged after count is >=3
        if (count >= 3 && largest_unchanged_count >= n) {
            break;
        }
    }

    return 0;
}
