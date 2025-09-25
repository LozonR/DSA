#include <stdio.h>
#include <stdlib.h>

void maxSubsequenceSum(int* sequence, int n);

int main(int argc, char **argv) {
  // argc and argv handle input when running file
  // argc is #arguments, so for ./linearTime 1 2 3, argc = 4
  // argv is an array of arguments
  int n = argc - 1;
  int *sequence = (int*)malloc(n*sizeof(int*));

  for (int i = 0; i < n; i++) {
    sequence[i] = atoi(argv[i + 1]);
    printf("%d ", sequence[i]);
  }
  printf("\n");

  maxSubsequenceSum(sequence, n);

  free(sequence);
}

void maxSubsequenceSum(int* sequence, int n) {
  int start = 0;
  int end = -1;
  int i = 1;
  int j = 1;
  int maxSum = 0;
  int sum = 0;
  while (j <= n) {
    sum += sequence[j - 1];
    if (sum > maxSum) {
      maxSum = sum;
      start = i;
      end = j;
      continue;
    }
    if (sum < 0) {
      i = j + 1;
      sum = 0;
    }
    j += 1;
  }

  printf("Start: %d\nEnd: %d\nMax Sum: %d\n", start, end, maxSum);
}
