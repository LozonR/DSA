#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define NUMGENERATED 50

/*
  Name: Riley Lozon
  Student id: 110162976
  Date: 2025/05/12 (Y/M/D)
*/

struct entry {
  int firstNumber;
  int secondNumber;
  int gcd;
  int count;
  int predicted;
};

void euclidsExtendedAlgorithm(int m, int n, struct entry* entry);
int min(int a, int b);

int main() {
  srand(time(NULL));

  struct entry* entries = (struct entry*)malloc(NUMGENERATED*sizeof(struct entry));
  
  for (int i = 0; i < NUMGENERATED; i++) {
    int m = rand() % 1000;
    int n = rand() % 1000;
    euclidsExtendedAlgorithm(m, n, &entries[i]);
  }

  printf("1st num\t\t2nd num\t\tgcd\t\tpredicted\tcount\t\tpredicted max count\n");
  for (int i = 0; i < NUMGENERATED; i++) {
    int minNum = min(entries[i].firstNumber, entries[i].secondNumber);
    int logCount = 2*(int)ceil(log(minNum) / log(2)) + 1;
    printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", entries[i].firstNumber, entries[i].secondNumber, entries[i].gcd, entries[i].predicted, entries[i].count, logCount);
  }
}

void euclidsExtendedAlgorithm(int m, int n, struct entry* entry) {
  entry -> firstNumber = m;
  entry -> secondNumber = n;
  
  int count = 0;
  // Step 1
  int uPrime = 1, vPrime = 0;
  int u = 0, v = 1;
  int mPrime = m, nPrime = n;

  while (mPrime % nPrime != 0) {
    // Step 3
    int t1 = u, t2 = v;
    u = uPrime - (mPrime / nPrime) * u;
    v = vPrime - (mPrime / nPrime) * v;
    uPrime = t1;
    vPrime = t2;

    // Step 4
    int r = mPrime % nPrime;
    mPrime = nPrime;
    nPrime = r;

    count += 1;
  }

  entry -> count = count;
  entry -> gcd = nPrime;
  entry -> predicted = u*m + v*n;
}

int min(int a, int b) {
  return a < b ? a : b;
}
