#pragma once
#define MAXSIZE 20
#define _CRT_SECURE_NO_WARNINGS





#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
	char type[15];
	int swaps;
	int comparisons;
} ttable;

extern ttable selection, insertion, mergeT, mergBUT, quick, shell;

extern int size;




void initArray(int* arr, int k);

void insertion_sort(int* arr);
void selectionSort(int array[]);
void shellSort(int array[]);
void swap(int array[], int i, int j);
void printArray(int array[]);
int less(int a, int b);
int isRestricted(int num, int restricted[], int rsize);
int getRestrictedRand(int min, int max, int restricted[], int rsize);
void mergesort(int array[], int l, int r);
void merge(int array[], int l, int m, int r);
int minimum(int x, int y);
void mergeBU(int array[], int l, int m, int r);
void mergesortBU(int array[]);
void quicksort(int array[], int l, int r);
int partition(int array[], int l, int r);
void print_tracking_table();
int compare(int i, int j);
void run_assignment4_partA();
void run_assignment4_partB();



void reset_counters();
int get_comparisons(const char* algo);
int get_swaps(const char* algo);
