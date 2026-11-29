#include "lib.h"

size;
int main(void) {

	srand(time(NULL));
	//the array for assignment 2
	int arr[MAXSIZE];

	printf("Randomized array for K\n");
	initArray(arr, 10);
	printArray(arr);

	printf("Insertionsort:\n");
	insertion_sort(arr);
	printArray(arr);

	initArray(arr, 10);
	printf("Selectionsort:\n");
	selectionSort(arr);
	printArray(arr);

	initArray(arr, 10);
	printf("Shellsort:\n");
	shellSort(arr);
	printArray(arr);


	printf("Mergesort:\n");
	initArray(arr, 50);
	mergesort(arr, 0, size - 1);
	printArray(arr);

	initArray(arr, 10);
	printf("Mergesort: Buttom-Up\n");
	mergesortBU(arr);
	printArray(arr);

	initArray(arr, 10);
	printf("Quicksort\n");
	quicksort(arr, 0, size - 1);
	printArray(arr);

	print_tracking_table();
	printf("\nTo check the size is : %d", size);

	//run_assignment4_partA();
	printf("\nTo check the size is : %d", size);


	run_assignment4_partB();

	return 0;
}
