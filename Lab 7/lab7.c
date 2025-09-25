#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

#define MAX 1000
#define MIN -1000
#define SHOW_SORTED_MAX 100
#define SEC_TO_MICROSEC 1000000

void insertionSort(int a[], int n);
void quickSort(int a[], int p, int q);
int partition(int a[], int p, int q);

int main(void) {
  struct timeval stopInsert, startInsert, stopQuick, startQuick;
  
  int n;
  
  srand(time(NULL));

  printf("Input length of array: ");
  scanf("%d", &n);

  int a[n];
  int aInsertion[n];


  for (int i = 0; i < n; i++) {
    a[i] = rand() % (MAX - MIN + 1) + MIN;
    aInsertion[i] = a[i];
  }

  gettimeofday(&startInsert, NULL);
  insertionSort(aInsertion, n);
  gettimeofday(&stopInsert, NULL);

  gettimeofday(&startQuick, NULL);
  quickSort(a, 0, n - 1);
  gettimeofday(&stopQuick, NULL);


  if (n <= SHOW_SORTED_MAX) {
    printf("Sorted: [");
    for (int i = 0; i < n; i++) {
      printf("%d", a[i]);
      if (i != n - 1) printf(", ");
    }
    puts("]");
    return 0;
  }

  long unsigned insertTime = SEC_TO_MICROSEC * (stopInsert.tv_sec - startInsert.tv_sec) + (stopInsert.tv_usec - startInsert.tv_usec);
  long unsigned quickTime = SEC_TO_MICROSEC * (stopQuick.tv_sec - startQuick.tv_sec) + (stopQuick.tv_usec - startQuick.tv_usec);


  printf("Time taken:\n\tInsertion Sort: %luμs\n\tQuick Sort: %luμs\n", insertTime, quickTime);
}

void insertionSort(int a[], int n) {
  for (int i = 1; i < n; i++) {
    int temp = a[i];
    int j = i;
    while (j > 0 && a[j - 1] > temp) {
      a[j] = a[j - 1];
      j -= 1;
    }
    a[j] = temp;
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
      // Swap without temp variable
      a[lp] = a[lp] ^ a[rp];
      a[rp] = a[lp] ^ a[rp];
      a[lp] = a[lp] ^ a[rp];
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

