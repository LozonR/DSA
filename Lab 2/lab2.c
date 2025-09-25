#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define SEQ_COUNT 10
#define LENGTH 15
#define MAX 99
#define MIN -99

typedef struct seq {
  int value;
  int startIndex;
  int segmentSum;
} sequence;

void maxSubseqSum();

int main() {
  srand(time(NULL));
  for (int i = 0; i < SEQ_COUNT; i++) {
    printf("%d: ", i + 1);
    maxSubseqSum();
  }
}

void maxSubseqSum() {
  sequence a[LENGTH];

  for (int i = 0; i < LENGTH; i++) {
    a[i].value = rand() % (MAX - MIN + 1) + MIN;

    printf("%d ", a[i].value);
    
    if (a[i].value < 0) {
      a[i].segmentSum = 0;
      a[i].startIndex = LENGTH;
    }
    else {
      a[i].segmentSum = a[i].value;
      a[i].startIndex = i;
    }
  }

  int max = a[0].value;
  int maxStart = LENGTH;
  int maxEnd = 0;
    
  for (int i = 1; i < LENGTH; i++) {
    if (a[i].value + a[i - 1].segmentSum > 0 && a[i - 1].startIndex != LENGTH) {
      a[i].startIndex = a[i - 1].startIndex;
      a[i].segmentSum = a[i].value + a[i - 1].segmentSum;
      if (a[i].segmentSum > max) {
        max = a[i].segmentSum;
        maxStart = a[i].startIndex;
        maxEnd = i;
      }
    }
  }

  printf("\n\tMax Sum: %d\n\tStart: %d\n\tEnd: %d\n", max, maxStart + 1, maxEnd + 1);
}
