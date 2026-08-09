#include <stdio.h>
#include <stdlib.h>

/* Exercise 7 - Pointer Power
 * Complete each TODO. Do not rename this file or change the prototypes.
 */

void swap(int *a, int *b);
void minMax(const int *arr, int n, int *minOut, int *maxOut);
void reverseArray(int *arr, int n);
int *maxPtr(int *arr, int n);
void addOneValue(int n);
void addOneReference(int *n);
int sumWithPointers(const int *arr, int n);
int runDynamicArrayDemo(void);

#ifndef EX7_NO_MAIN
int main(void)
{
    printf("Exercise 7 - Pointer Power\n");
    printf("Complete the TODO functions and add your required tests.\n");
    int x = 5, y = 10;
    printf("[Test swap] Expected: x=10, y=5 | ");
    swap(&x, &y);
    printf("Actual: x=%d, y=%d\n", x, y);

    // 2. minMax Test
    int testArr[] = {12, 3, 45, -5, 22};
    int min, max;
    minMax(testArr, 5, &min, &max);
    printf("[Test minMax] Expected: min=-5, max=45 | Actual: min=%d, max=%d\n", min, max);

    // 3. reverseArray Test
    int revArr[] = {1, 2, 3, 4, 5};
    reverseArray(revArr, 5);
    printf("[Test reverseArray] Expected: 5 4 3 2 1 | Actual: ");
    for (int i = 0; i < 5; i++) printf("%d ", revArr[i]);
    printf("\n");

    // 4. maxPtr Test
    int *pMax = maxPtr(testArr, 5);
    printf("[Test maxPtr] Expected: 45 | Actual: %d\n", pMax ? *pMax : 0);

    // 5. Pass-by-Value vs Pass-by-Reference Test
    int val = 100;
    addOneValue(val);
    printf("[Test addOneValue] Expected: 100 | Actual: %d\n", val);
    addOneReference(&val);
    printf("[Test addOneReference] Expected: 101 | Actual: %d\n", val);

    // 6. sumWithPointers Test
    int sum = sumWithPointers(testArr, 5);
    printf("[Test sumWithPointers] Expected: 77 | Actual: %d\n\n", sum);

    /* TODO: Add expected/actual tests here. */
  
    /* TODO: Call runDynamicArrayDemo() when ready. */
    runDynamicArrayDemo();
    return 0;
}
#endif

void swap(int *a, int *b)
{
    if (a == NULL || b == NULL){
        return;
    }
    int temp = *a;

    *a = *b;
    *b = temp;
    
    /* TODO: Return safely if either pointer is NULL, then swap values. */
    (void)a;
    (void)b;
}

void minMax(const int *arr, int n, int *minOut, int *maxOut)
{
    /* TODO: Validate inputs, then write min and max through output pointers. */
    if (arr == NULL || n <= 0 || minOut == NULL || maxOut == NULL){
        return;
    }
    *minOut = arr[0];
    *maxOut = arr[0];

    for (int i= 0; i < n; i++){
        if (arr[i] < *minOut){
            *minOut = arr[i];
        }
        if (arr[i] > *maxOut){
            *maxOut = arr[i];
        }
    }
    (void)arr;
    (void)n;
    (void)minOut;
    (void)maxOut;
}

void reverseArray(int *arr, int n)
{
    /* TODO: Reverse the original array in place. */
    if (arr == NULL || n <= 0){
        return;
    }
    for (int i = 0; i < n / 2; i++){
        int temp = arr[i];
        arr[i] = arr[n - 1 - i];
        arr[n - 1 - i] = temp;
    }
    (void)arr;
    (void)n;
}

int *maxPtr(int *arr, int n)
{
    /* TODO: Return a pointer to the largest element, or NULL for invalid input. */
    if (arr == NULL || n <= 0){
        return NULL;
    }
    for (int i= 0; i <n; i++){
        if (arr[i] > *arr){
            arr = &arr[i];
        }
    }
    (void)arr;
    (void)n;
    return NULL;
}

void addOneValue(int n)
{
    /* Pass-by-value demonstration: only the local copy changes. */

    n++;
    (void)n;
}

void addOneReference(int *n)
{
    /* TODO: Check n, then increment the caller's value. */
    if (n == NULL){
        return;
    }

    (*n)++;
    (void)n;
}

int sumWithPointers(const int *arr, int n)
{
    /* TODO:
     * - Return 0 for arr == NULL or n <= 0.
     * - Use pointer traversal only.
     * - Do not use arr[i] in this function.
     */
    if (arr == NULL || n <= 0){
        return 0;}
    int sum = 0;
    const int *ptr = arr;

    for (int i = 0; i < n; i++){
        sum += *ptr;
        ptr++;
    }
   
    
    //p++ moves to the next int rather than the next byte because
    //the pointer is of type int* and the size of int is 4 bytes
    
    return sum;
}

int runDynamicArrayDemo(void)
{
    /* TODO:
     * 1. Read n and reject n <= 0.
     * 2. Allocate exactly n integers.
     * 3. Check malloc() for NULL.
     * 4. Read values and calculate the average.
     * 5. Call reverseArray() and print the reversed array.
     * 6. free() exactly once and set the pointer to NULL.
     */
    int n;
    
    printf("Enter the number of Integers:\n");
    scanf("%d", &n);
    if (n <= 0){
        printf("invalid input \n");
        
    }
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL){
        printf("Memory allocation failed\n");
        return 1;
    }
    for (int i = 0; i < n; i++){
        printf("Enter Value: %d\n", i +1);
        scanf("%d", &arr[i]);

    }
    int sum = 0; 
    for (int i = 0; i < n; i++){
        sum += arr[i];
    }
    double average = (double)sum / n;
    reverseArray(arr, n);
    printf("Reversed Array: ");
    for (int i = 0; i < n; i++){
        printf("%d ", arr[i]);
    }
    printf("\nAverage: %.2f\n", average);

    free(arr);

    return 0;
}