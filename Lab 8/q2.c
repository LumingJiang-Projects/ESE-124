#include <stdio.h>

// Function to find the maximum area of water
int maxArea(int* height, int heightSize) {
    int left = 0;                   // left pointer
    int right = heightSize - 1;     // right pointer
    int maxArea = 0;                // store maximum area found

    // Continue until the two pointers meet
    while (left < right) {
        // Find the smaller height
        int minHeight = (height[left] < height[right]) ? height[left] : height[right];

        // Calculate width
        int width = right - left;

        // Calculate current area
        int area = minHeight * width;

        // Update maximum area if current area is larger
        if (area > maxArea)
            maxArea = area;

        // Move the pointer that has the smaller height
        if (height[left] < height[right])
            left++;
        else
            right--;
    }

    return maxArea;
}

// Function to test maxArea
int main() {
    // Example list of line heights
    int height[] = {1, 5, 6, 3, 4, 2};
    int size = sizeof(height) / sizeof(height[0]);

    int result = maxArea(height, size);

// Print the result
    printf("The maximum amount of water the lines can hold is: %d\n", result);

    return 0;
}
