#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

#define MAX 1000
#define MIN -1000
#define SHOW_SORTED_MAX 100
#define SEC_TO_MICROSEC 1000000

void heapSort(int[], int);
void buildHeap(int[], int);
void heapify(int[], int, int);
void swap(int*, int*);

void quickSort(int[], int, int);
int partition(int[], int, int);

void printArray(int[], int);

int main() {
  struct timeval stopHeap, startHeap, stopQuick, startQuick;
  
  int n;
  
  srand(time(NULL));

  printf("Input length of array: ");
  scanf("%d", &n);

  int a[n];
  int aHeap[n];


  for (int i = 0; i < n; i++) {
    a[i] = rand() % (MAX - MIN + 1) + MIN;
    aHeap[i] = a[i];
  }

  gettimeofday(&startHeap, NULL);
  heapSort(aHeap, n);
  gettimeofday(&stopHeap, NULL);

  gettimeofday(&startQuick, NULL);
  quickSort(a, 0, n - 1);
  gettimeofday(&stopQuick, NULL);


  if (n <= SHOW_SORTED_MAX) {
    printf("Heap Sort: [");
    for (int i = 0; i < n; i++) {
      printf("%d", aHeap[i]);
      if (i != n - 1) printf(", ");
    }
    puts("]");

    printf("Quick Sort: [");
    for (int i = 0; i < n; i++) {
      printf("%d", a[i]);
      if (i != n - 1) printf(", ");
    }
    puts("]");
    return 0;
  }

  long unsigned insertTime = SEC_TO_MICROSEC * (stopHeap.tv_sec - startHeap.tv_sec) + (stopHeap.tv_usec - startHeap.tv_usec);
  long unsigned quickTime = SEC_TO_MICROSEC * (stopQuick.tv_sec - startQuick.tv_sec) + (stopQuick.tv_usec - startQuick.tv_usec);


  printf("Time taken:\n\tHeap Sort: %luμs\n\tQuick Sort: %luμs\n", insertTime, quickTime);

}

void heapSort(int A[], int n) {
  buildHeap(A, n);
  int i = n - 1;
  while (i > 0) {
    swap(&A[0], &A[i]);
    heapify(A, 0, i - 1);
    i -= 1;
  }
}

void buildHeap(int A[], int n) {
  for (int i = n - 1; i >= 0; i--) {
    heapify(A, i, n);
  }
}

void heapify(int A[], int i, int j) {
  int k;
  
  if (j < 2*i) {
    return;
  }
  if (j == 2*i) {
    k = 2*i;
  }
  if (j > 2*i) {
    k = 2*i;
    if (A[2*i] < A[2*i + 1]) {
      k += 1;
    }
  }
  if (A[k] > A[i]) {
    swap(&A[i], &A[k]);
    heapify(A, k, j);
  }
}

int partition(int a[], int p, int q) {
  int c = a[p];
  int lp = p - 1;
  int rp = q + 1;
  while (lp < rp) {
    do {
      lp += 1;
    } while (a[lp] < c);
    do {
      rp -= 1;
    } while (a[rp] > c);
    if (lp < rp) {
      swap(&a[lp], &a[rp]);
    }
  }
  return rp;
}

void quickSort(int a[], int p, int q) {
  if (p < q) {
    int r = partition(a, p, q);
    quickSort(a, p, r);
    quickSort(a, r + 1, q);
  }
  else {
    return;
  }
}

void swap(int* i, int* j) {
  *i = *i ^ *j;
  *j = *i ^ *j;
  *i = *i ^ *j;
}

void printArray(int A[], int n) {
  printf("[");
  for (int i = 0; i < n; i++) {
    printf("%d", A[i]);
    if (i != n - 1) printf(", ");
  }
  printf("]\n");
}
