
#include "lib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Tracking table definitions
ttable selection;
ttable insertion;
ttable mergeT;
ttable mergBUT;
ttable quick;
ttable shell;

int size = 20;

void initArray(int* arr, int k) {
	// Initialize array from 1 to size
	for (int i = 0; i < size; i++) {
		arr[i] = i + 1;
	}

	if (k > size) k = size;

	// Fully shuffle the array when k == size
	if (k == size) {
		for (int i = 0; i < size; i++) {
			int j = rand() % size;
			swap(arr, i, j);
		}
	}

	if (k < size) {
		int oldSize = size - k;
		int* arr_old = malloc((oldSize) * sizeof(int));
		int* arr_new = malloc(k * sizeof(int));
		int* restricted = malloc(k * sizeof(int));
		if (!arr_old || !arr_new || !restricted) {
			printf("Memory allocation failed.\n");
			free(arr_old);
			free(arr_new);
			free(restricted);
			return;
		}

		int rsize = k;
		memset(restricted, -1, k * sizeof(int));

		for (int i = 0; i < k; i++) {
			int x = getRestrictedRand(0, size - 1, restricted, i);
			arr_new[i] = arr[x];
			restricted[i] = x;
			arr[x] = -1;
		}

		int old_index = 0;
		for (int i = 0; i < size; i++) {
			if (arr[i] != -1) {
				arr_old[old_index++] = arr[i];
			}
		}

		for (int i = 0; i < old_index; i++) {
			arr[i] = arr_old[i];
		}
		for (int i = 0; i < k; i++) {
			arr[old_index + i] = arr_new[i];
		}

		free(arr_old);
		free(arr_new);
		free(restricted);
	}
}


void insertion_sort(int* arr) {
	strcpy(insertion.type, "Insertion");
	insertion.comparisons = 0;
	insertion.swaps = 0;
	for (int i = 1; i < size; i++) {
		for (int j = i; j > 0; j--) {
			
			if (less(arr[j], arr[j - 1])) {
				insertion.comparisons++;
				swap(arr, j, j - 1);
				insertion.swaps++;
			}
			else {
                insertion.comparisons++;  // ?Still count the failed comparison once
                break;
            }
		}
	}
}

void selectionSort(int* array) {
	strcpy(selection.type, "Selectionsort");
	selection.swaps = 0;
	selection.comparisons = 0;
	for (int i = 0; i < size; i++) {
		int min = i;
		for (int j = i + 1; j < size; j++) {
			selection.comparisons++;
			if (less(array[j], array[min])) {
				min = j;
			}
		}
		if (i != min) {
			swap(array, i, min);
			selection.swaps++;
		}
	}
}

void shellSort(int* array) {
	strcpy(shell.type, "Shellsort");
	shell.comparisons = 0;
	shell.swaps = 0;
	for (int interval = size / 2; interval > 0; interval /= 2) {
		for (int i = interval; i < size; i++) {
			int temp = array[i];
			int j;
			shell.comparisons++;
			for (j = i; j >= interval && array[j - interval] > temp; j -= interval) {
				array[j] = array[j - interval];
			}
			array[j] = temp;
			shell.swaps++;
		}
	}
}

void mergesort(int* array, int l, int r) {
	strcpy(mergeT.type, "Mergsort");
	mergeT.comparisons = 0;
	mergeT.swaps = 0;
	// End of recursion reached?
	if (l >= r)
		return;

	int m = l + (r - l) / 2;
	mergesort(array, l, m);
	mergesort(array, m + 1, r);
	merge(array, l, m, r);
	return;
}
// Iterative mergesort function to sort arr[0...n-1] 

void mergesortBU(int* array) {

	strcpy(mergBUT.type, "Mergsort BU");
	mergBUT.comparisons = 0;
	mergBUT.swaps = 0;
	// For current size of subarrays to be merged
	// curr_size varies from 1 to n/2
	int currSize = 0;
	// For picking starting index of left subarray
	// to be merged
	int leftStart = 0;

	// Merge subarrays in bottom up manner. First merge subarrays of
	// size 1 to create sorted subarrays of size 2, then merge subarrays
	// of size 2 to create sorted subarrays of size 4, and so on.
	for (currSize = 1; currSize <= size - 1; currSize = 2 * currSize) {
		// Pick starting point of different subarrays of current size
		for (leftStart = 0; leftStart < size - 1; leftStart += 2 * currSize) {
			// Find ending point of left subarray. mid+1 is starting
			// point of right
			int mid = minimum(leftStart + currSize - 1, size - 1);

			int right_end = minimum(leftStart + 2 * currSize - 1, size - 1);

			// Merge Subarrays arr[left_start...mid] & arr[mid+1...right_end]
			mergeBU(array, leftStart, mid, right_end);
		}
	}
}

void quicksort(int* array, int l, int r) {
	if (l == 0 && r == size - 1) {
		strcpy(quick.type, "Quicksort");
		quick.comparisons = 0;
		quick.swaps = 0;
	}
	//printArray(array);
	if (r - l <= 0)
		return;
	//printf("r: %d, array[r]: %d, l: %d, array[l]: %d\n\n", r, array[r], l, array[l]);
	int m = partition(array, l, r);
	quicksort(array, l, m - 1);
	quicksort(array, m + 1, r);
}






//Helper function

//to detect if the number has already been generated
int isRestricted(int num, int restricted[], int rsize) {
	for (int i = 0; i < rsize; i++) {
		if (num == restricted[i]) return 1;
	}
	return 0;
}

int getRestrictedRand(int min, int max, int restricted[], int rsize) {
	int num;
	do {
		num = rand() % (max - min + 1) + min;
	} while (isRestricted(num, restricted, rsize));
	return num;
}

// swaps the value of two integers
void swap(int array[], int i, int j) {
	int temp = array[i];
	array[i] = array[j];
	array[j] = temp;
}

//prints an array
void printArray(int array[]) {
	for (int i = 0; i < size; i++) {
		printf("%4d", array[i]);
	}
	printf("\n\n");
}


//compares two numbers 
int less(int a, int b) {
	return a < b;
}

// Utility function to find minimum of two integers
int minimum(int x, int y) {
	return (x < y) ? x : y;
}

// Merges two subarrays of arr[].
// First subarray is arr[l..m]
// Second subarray is arr[m+1..r]
void merge(int array[], int l, int m, int r) {
	int i = 0, j = 0, k = 0;
	int leftSize = m - l + 1;
	int rightSize = r - m;

	// create temp arrays 
	int* leftArray = malloc(leftSize * sizeof(int));
	int* rightArray = malloc(rightSize * sizeof(int));

	if (!leftArray || !rightArray) {
		printf("Memory allocation failed.\n");
		free(leftArray);
		free(rightArray);
		return;
	}

	// Copy data to temp arrays leftArray[] and rightArray[] 
	for (i = 0; i < leftSize; i++)
		leftArray[i] = array[l + i];
	for (j = 0; j < rightSize; j++)
		rightArray[j] = array[m + 1 + j];

	// Merge the temp arrays back into array[l..r]
	// Initial index of first subarray
	i = 0;
	// Initial index of second subarray
	j = 0;
	// Initial index of merged subarray
	k = l;

	while ((i < leftSize) && (j < rightSize)) {
		if (leftArray[i] <= rightArray[j]) {
			mergeT.comparisons++;
			array[k] = leftArray[i];
			i++;
		}
		else {
			mergeT.comparisons++;
			array[k] = rightArray[j];
			j++;
		}
		k++;
	}

	// Copy the remaining elements of left side[], if there	are any 
	while (i < leftSize) {
		array[k] = leftArray[i];
		i++;
		k++;
	}

	// Copy the remaining elements of R[], if thereare any 

	while (j < rightSize) {
		array[k] = rightArray[j];
		j++;
		k++;
	}
	free(leftArray);
	free(rightArray);
}


// Function to merge the two haves arr[l..m] and arr[m+1..r] of array arr[] 
void mergeBU(int array[], int l, int m, int r) {
	int i = 0, j = 0, k = 0;
	int leftSize = m - l + 1;
	int rightSize = r - m;

	// create temp arrays 
	int* leftPart = malloc(leftSize * sizeof(int));
	int* rightPart = malloc(rightSize * sizeof(int));

	if (!leftPart || !rightPart) {
		printf("Memory allocation failed");
		free(leftPart);
		free(rightPart);
		return;
	}

	// Copy data to temp arrays L[] and R[] 
	for (i = 0; i < leftSize; i++)
		leftPart[i] = array[l + i];
	for (j = 0; j < rightSize; j++)
		rightPart[j] = array[m + 1 + j];

	// Merge the temp arrays back into arr[l..r
	i = 0;
	j = 0;
	k = l;
	while (i < leftSize && j < rightSize) {
		if (leftPart[i] <= rightPart[j]) {
			mergBUT.comparisons++;
			array[k] = leftPart[i];
			i++;
		}
		else {
			mergBUT.comparisons++;
			array[k] = rightPart[j];
			j++;
		}
		k++;
	}

	// Copy the remaining elements of L[], if there are any 
	while (i < leftSize) {
		array[k] = leftPart[i];
		i++;
		k++;
	}

	// Copy the remaining elements of R[], if there are any 
	while (j < rightSize) {
		array[k] = rightPart[j];
		j++;
		k++;
	}
	free(leftPart);
	free(rightPart);
}


int partition(int array[], int l, int r) {
	int i = l - 1;
	int j = r;
	while (1) {
		// find item on left
		while (compare(array[++i], array[r]))
			quick.comparisons++;
		if (i == r)
			// to swap
			break;
		// find item on right
		while (compare(array[r], array[--j]))
			quick.comparisons++;
		// to swap
		if (j == l)
			break;
		// do pointers cross ?
		if (i >= j)
			break;
		// otherwise do swap
		swap(array, i, j);
		quick.swaps++;
	}
	// final swap
	swap(array, i, r);
	quick.swaps++;
	// return index of cross point
	return i;
}


int compare(int i, int j) {
	if (i < j)
		return 1;
	else
		return 0;
}

void print_tracking_table() {
	printf("\n%-15s %-10s %-12s\n", "Sort Type", "Swaps", "Comparisons");
	printf("-----------------------------------------\n");
	printf("%-15s %-10d %-12d\n", insertion.type, insertion.swaps, insertion.comparisons);
	printf("%-15s %-10d %-12d\n", selection.type, selection.swaps, selection.comparisons);
	printf("%-15s %-10d %-12d\n", shell.type, shell.swaps, shell.comparisons);
	printf("%-15s %-10d %-12d\n", mergeT.type, mergeT.swaps, mergeT.comparisons);
	printf("%-15s %-10d %-12d\n", mergBUT.type, mergBUT.swaps, mergBUT.comparisons);
	printf("%-15s %-10d %-12d\n", quick.type, quick.swaps, quick.comparisons);
}



int get_comparisons(const char* algo) {
	if (strcmp(algo, "Insertion") == 0) return insertion.comparisons;
	if (strcmp(algo, "Selection") == 0) return selection.comparisons;
	if (strcmp(algo, "Shell") == 0) return shell.comparisons;
	if (strcmp(algo, "Merge") == 0) return mergeT.comparisons;
	if (strcmp(algo, "MergeBU") == 0) return mergBUT.comparisons;
	if (strcmp(algo, "Quick") == 0) return quick.comparisons;
	return 0;
}

int get_swaps(const char* algo) {
	if (strcmp(algo, "Insertion") == 0) return insertion.swaps;
	if (strcmp(algo, "Selection") == 0) return selection.swaps;
	if (strcmp(algo, "Shell") == 0) return shell.swaps;
	if (strcmp(algo, "Merge") == 0) return mergeT.swaps;
	if (strcmp(algo, "MergeBU") == 0) return mergBUT.swaps;
	if (strcmp(algo, "Quick") == 0) return quick.swaps;
	return 0;
}



void run_assignment4_partA() {
	printf("\nAssignment 4 - Part A: Effect of Unsorted Elements (k)\n");
	printf("========================================================\n");

	size = 50000;  // assign your working array size here
	int* array = malloc(size * sizeof(int));
	if (!array) {
		printf("Memory allocation failed for Part A.\n");
		return;
	}

	printf("%-10s | %-20s | %-20s\n", "k", "SelectionSort Time (ms)", "MergeSort Time (ms)");
	printf("------------------------------------------------------------\n");

	for (int k = 500; k <= size; k *= 2) {
		double sel_total_time = 0, merge_total_time = 0;

		for (int i = 0; i < 5; i++) {
			initArray(array, k);  // Use new initArray with size
			clock_t start = clock();
			selectionSort(array);  // Use updated selectionSort
			clock_t end = clock();
			sel_total_time += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;

			initArray(array, k);  // Reinitialize before merge sort
			start = clock();
			mergesort(array, 0, size - 1);  // OK as-is
			end = clock();
			merge_total_time += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
		}

		printf("%-10d | %-20.2f | %-20.2f\n", k, sel_total_time / 5.0, merge_total_time / 5.0);
	}

	free(array);
}



void run_assignment4_partB() {
	printf("\nAssignment 4 - Part B: Effect of Array Size\n");
	printf("===========================================\n");

	int sizes[] = { 100, 200, 500, 1000 };
	for (int s = 0; s < 4; s++) {
		size = sizes[s];
		int* array = malloc(size * sizeof(int));
		if (!array) {
			printf("Memory allocation failed for size %d.\n", size);
			continue;
		}

		printf("\nArray Size = %d\n", size);
		printf("%-12s | %-10s | %-12s | %-10s\n", "Algorithm", "Time (ms)", "Comparisons", "Swaps");
		printf("-------------------------------------------------------------\n");

		const char* algos[] = { "Insertion", "Selection", "Shell", "Merge", "MergeBU", "Quick" };
		void (*functions[])(int*) = { insertion_sort, selectionSort, shellSort, NULL, NULL, NULL };

		for (int i = 0; i < 6; i++) {
			double total_time = 0;
			int total_comps = 0, total_swaps = 0;

			for (int r = 0; r < 5; r++) {
				initArray(array, size);

				clock_t start = clock();
				if (strcmp(algos[i], "Merge") == 0) {
					mergesort(array, 0, size - 1);
				}
				else if (strcmp(algos[i], "MergeBU") == 0) {
					mergesortBU(array);
				}
				else if (strcmp(algos[i], "Quick") == 0) {
					quicksort(array, 0, size - 1);
				}
				else {
					functions[i](array);
				}

				clock_t end = clock();
				total_time += ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
				total_comps += get_comparisons(algos[i]);
				total_swaps += get_swaps(algos[i]);
			}
			printf("%-12s | %-10.2f | %-12d | %-10d\n", algos[i], total_time / 5.0, total_comps / 5, total_swaps / 5);
		}
		free(array);
	}
}


