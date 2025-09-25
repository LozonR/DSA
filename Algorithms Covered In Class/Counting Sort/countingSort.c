#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN -8
#define MAX 8
#define LEN 5

void generate(int a[], int n);
void countingSort(int a[], int n);

int main(void) {
  int* a = (int*)malloc(LEN*sizeof(int));

  generate(a, LEN);

  for (int i = 0; i < LEN; i++) {
    printf("%d ", a[i]);
  }

  countingSort(a, LEN);

  printf("\n");
  for (int i = 0; i < LEN; i++) {
    printf("%d ", a[i]);
  }
  printf("\n");

  free(a);
}

void generate(int a[], int n) {
  srand(time(NULL));

  for (int i = 0; i < n; i++) {
    a[i] = rand() % (MAX - MIN + 1) + MIN;
  }
}

void countingSort(int a[], int n) {
  int c[MAX - MIN];
  int b[n];

  for (int i = 0; i < MAX - MIN; i++) {
    c[i] = 0;
  }

  for (int i = 0; i < n; i++) {
    c[a[i] - MIN] += 1;
  }

  for (int i = 1; i < MAX - MIN; i++) {
    c[i] += c[i - 1];
  }

  for (int i = n - 1; i >= 0; i--) {
    b[c[a[i] - MIN]] = a[i];
    c[a[i] - MIN] -= 1;
  }

  memcpy(a, b, n*sizeof(int));
}
