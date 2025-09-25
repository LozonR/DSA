#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_GAP 3

int listSearch(int a[], int n, int x);

int main(void) {
  int listSize;

  printf("Input number of elements: ");
  scanf("%d", &listSize);

  int* list = (int*)calloc(listSize, sizeof(int));

  srand(time(NULL));
  list[0] = pow(-1, rand()) * (rand() % 50);
  printf("A = %d, ", list[0]);
  for (int i = 1; i < listSize; i++) {
    list[i] = rand() % (MAX_GAP + 1) + list[i - 1] + 1;
    printf("%d", list[i]);
    if (i != listSize - 1) printf(", ");
  }
  printf("\n");

  for (int i = 0; i < listSize; i++) {
    list[i] -= i;
  }

  int m;
  if ((m = listSearch(list, listSize, 0)) != -1) {
    printf("A[%d] == %d\n", m, m);
  }

  free(list);  
}

int listSearch(int a[], int n, int x) {
  int l = 0;
  int r = n - 1;

  while (l <= r) {
    int m = (l + r) / 2;

    if (a[m] == x) {
      return m;
    }

    if (a[m] < x) {
      l = m + 1;
    }
    if (a[m] > x) {
      r = m - 1;
    }
  }
  return -1;
}
