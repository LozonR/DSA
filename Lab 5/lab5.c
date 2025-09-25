#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUMSEQ 15
#define LENGTH 10
#define MAX 100
#define MIN -100

typedef struct mcs {
  int left;
  int right;
  int sum;
} mcsData;

mcsData* maxSubDNC(int s[], int lower, int upper);
mcsData* straddlingLeftRight(int s[], int mid, int left, int right, int limit);

int main(void) {
  srand(time(NULL));
  
  for (int i = 0; i < NUMSEQ; i++) {
    printf("Sequence %d: [", i + 1);
    mcsData* print = NULL;
    int sequence[LENGTH];
    
    for (int j = 0; j < LENGTH; j++) {
      sequence[j] = rand() % (MAX - MIN + 1) + MIN;
      printf("%d", sequence[j]);
      if (j != LENGTH - 1) printf(" ");
    }
    puts("]");

    print = maxSubDNC(sequence, 0, LENGTH - 1);

    printf("\tLeft: %d\n\tRight: %d\n\tSum: %d\n\n", print -> left, print -> right, print -> sum);
    free(print);
  }
}

mcsData* maxSubDNC(int s[], int l, int r) {
  mcsData* rtn = (mcsData*)malloc(sizeof(mcsData));
  if (l == r) {
    if (s[l] < 0) {
      rtn -> left = 0;
      rtn -> right = -1;
      rtn -> sum = 0;
      return rtn;
    }
    else {
      rtn -> left = l;
      rtn -> right = r;
      rtn -> sum = s[l];
      return rtn;
    }
  }
  else {
    int m = (l + r)/2;
    mcsData* leftSum = maxSubDNC(s, l, m);
    mcsData* rightSum = maxSubDNC(s, m + 1, r);
    mcsData* maxSuffix = straddlingLeftRight(s, m, l, r, 1);
    mcsData* maxPrefix = straddlingLeftRight(s, m, l, r, 0);

    if (leftSum -> sum >= rightSum -> sum && leftSum -> sum >= maxPrefix -> sum + maxSuffix -> sum) {
      free(maxPrefix);
      free(maxSuffix);
      return leftSum;
    }
    else if (rightSum -> sum >= leftSum -> sum && rightSum -> sum >= maxPrefix -> sum + maxSuffix -> sum) {
      free(maxPrefix);
      free(maxSuffix);
      return rightSum;
    }
    else {
      rtn -> left = maxPrefix -> left;
      rtn -> right = maxSuffix -> right;
      rtn -> sum = maxPrefix -> sum + maxSuffix -> sum;
      free(maxPrefix);
      free(maxSuffix);
      return rtn;
    }
  }
  return rtn;
}

mcsData* straddlingLeftRight(int s[], int mid, int left, int right, int limit) {
  mcsData* rtn = (mcsData*)malloc(sizeof(mcsData));
  if (limit == 0) {
    int start = mid;
    int end = mid + 1;
    int maxSum = 0;
    int i = 1;
    int j = mid;
    int sum = 0;

    while (j >= left) {
      sum += s[j];
      if (sum > maxSum) {
        maxSum = sum;
        end = j;
        j -= 1;
        continue;
      }
      j -= 1;
    }

    rtn -> right = mid;
    rtn -> left = end;
    rtn -> sum = maxSum;
  }
  else {
    int start = mid + 1;
    int end = mid;
    int maxSum = 0;
    int i = 1;
    int j = mid + 1;
    int sum = 0;

    while (j <= right) {
      sum += s[j];
      if (sum > maxSum) {
        maxSum = sum;
        end = j;
        j += 1;
        continue;
      }
      j += 1;
    }

    rtn -> left = mid + 1;
    rtn -> right = end;
    rtn -> sum = maxSum;
  }
  return rtn;
}
