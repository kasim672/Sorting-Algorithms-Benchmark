#include <stdio.h> 
#include <stdlib.h> 
#include <time.h> 

// Function to swap two elements 
void swap(int *a, int *b) { 
    int temp = *a; 
    *a = *b; 
    *b = temp; 
} 

/* ---------------- MERGE SORT ---------------- */ 
void merge(int arr[], int l, int m, int r) { 
    int n1 = m - l + 1; 
    int n2 = r - m; 
    int L[n1], R[n2]; 
    for (int i = 0; i < n1; i++) L[i] = arr[l + i]; 
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j]; 
    int i = 0, j = 0, k = l; 
    while (i < n1 && j < n2) 
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++]; 
    while (i < n1) arr[k++] = L[i++]; 
    while (j < n2) arr[k++] = R[j++]; 
} 

void mergeSort(int arr[], int l, int r) { 
    if (l < r) { 
        int m = l + (r - l) / 2; 
        mergeSort(arr, l, m); 
        mergeSort(arr, m + 1, r); 
        merge(arr, l, m, r); 
    } 
} 

/* ---------------- QUICK SORT ---------------- */ 
int partition(int arr[], int low, int high) { 
    int pivot = arr[high]; 
    int i = low - 1; 
    for (int j = low; j < high; j++) { 
        if (arr[j] < pivot) { 
            i++; 
            swap(&arr[i], &arr[j]); 
        } 
    } 
    swap(&arr[i + 1], &arr[high]); 
    return (i + 1); 
} 

void quickSort(int arr[], int low, int high) { 
    if (low < high) { 
        int pi = partition(arr, low, high); 
        quickSort(arr, low, pi - 1); 
        quickSort(arr, pi + 1, high); 
    } 
} 

/* ---------------- HEAP SORT ---------------- */ 
void heapify(int arr[], int n, int i) { 
    int largest = i; 
    int l = 2 * i + 1; 
    int r = 2 * i + 2; 

    if (l < n && arr[l] > arr[largest]) largest = l; 
    if (r < n && arr[r] > arr[largest]) largest = r; 

    if (largest != i) { 
        swap(&arr[i], &arr[largest]); 
        heapify(arr, n, largest); 
    } 
} 

void heapSort(int arr[], int n) { 
    for (int i = n / 2 - 1; i >= 0; i--) 
        heapify(arr, n, i); 
    for (int i = n - 1; i > 0; i--) { 
        swap(&arr[0], &arr[i]); 
        heapify(arr, i, 0); 
    } 
} 

/* ---------------- MAIN PROGRAM ---------------- */ 
void printArray(int arr[], int n) { 
    for (int i = 0; i < n; i++) 
        printf("%d ", arr[i]); 
    printf("\n"); 
} 

void copyArray(int src[], int dest[], int n) { 
    for (int i = 0; i < n; i++) 
        dest[i] = src[i]; 
} 

int main() { 
    int n; 
    printf("Enter number of prices: "); 
    scanf("%d", &n); 

    int prices[n]; 
    srand(time(0)); 

    printf("Original Price List:\n"); 
    for (int i = 0; i < n; i++) { 
        prices[i] = rand() % 10000;  // random prices 
        printf("%d ", prices[i]); 
    } 
    printf("\n\n"); 

    int arr1[n], arr2[n], arr3[n]; 
    copyArray(prices, arr1, n); 
    copyArray(prices, arr2, n); 
    copyArray(prices, arr3, n); 

    int choice;
    printf("Choose a sorting algorithm:\n");
    printf("1. Merge Sort\n");
    printf("2. Quick Sort\n");
    printf("3. Heap Sort\n");
    printf("Enter your choice (1/2/3): ");
    scanf("%d", &choice);

    clock_t start, end;
    
    // Perform the selected sorting algorithm
    switch(choice) {
        case 1:
            // Merge Sort 
            start = clock(); 
            mergeSort(arr1, 0, n - 1); 
            end = clock(); 
            printf("\nSorted List (Merge Sort):\n");
            printArray(arr1, n);
            break;
        
        case 2:
            // Quick Sort 
            start = clock(); 
            quickSort(arr2, 0, n - 1); 
            end = clock(); 
            printf("\nSorted List (Quick Sort):\n");
            printArray(arr2, n);
            break;

        case 3:
            // Heap Sort 
            start = clock(); 
            heapSort(arr3, n); 
            end = clock(); 
            printf("\nSorted List (Heap Sort):\n");
            printArray(arr3, n);
            break;

        default:
            printf("Invalid choice!\n");
            return 1;
    }

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC; 
    printf("\nExecution Time: %.6f seconds\n", time_taken);

    return 0; 
}
