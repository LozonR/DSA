#include <stdio.h>
#include <time.h>
#include <unistd.h>

#define F0 0
#define F1 1

long long int recursiveFib(int n);
long long int iterativeFib(int n);
long long int dpRecursiveFib(int n, long long int* dp);
void run(int fibn);
long get_nanos(void);

int main(void) {
  int fibn;
  printf("Calculate which fib? ");
  scanf("%d", &fibn);
  run(fibn);
}

void run(int fibn) {
  long startRecursive = get_nanos();
  printf("Recursive   : %lld\n", recursiveFib(fibn));
  long endRecursive = get_nanos();

  sleep(1);
  
  long startIterative = get_nanos();
  printf("Iterative   : %lld\n", iterativeFib(fibn));
  long endIterative = get_nanos();

  sleep(1);

  long long int dp[fibn + 1];
  for (int i = 0; i < fibn + 1; i++) {
    dp[i] = 0;
  }
  dp[1] = 1;

  long dpStart = get_nanos();
  printf("DP Recursive: %lld\n\n", dpRecursiveFib(fibn, dp));
  long dpEnd = get_nanos();


  printf("Recursive   : %ld ns\nIterative   : %ld ns\nDP Recursive: %ld ns\n", endRecursive - startRecursive, endIterative - startIterative, dpEnd - dpStart);
}

long long int recursiveFib(int n) {
  if (n <= 1) {
    return n;
  }
  return recursiveFib(n - 1) + recursiveFib(n - 2);
}

long long int iterativeFib(int n) {
  long long int f0 = F0;
  long long int f1 = F1;
  for (int i = 0; i < n; i++) {
    int temp = f0;
    f0 = f1;
    f1 += temp;
  }
  return f0;
}

long long int dpRecursiveFib(int n, long long int* dp) {
  if (dp[n] != 0) return dp[n];
  if (n <= 1) return n;
  return dp[n] = dpRecursiveFib(n - 1, dp) + dpRecursiveFib(n - 2, dp);
}

long get_nanos(void) {
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (long)ts.tv_sec * 1000000000L + ts.tv_nsec;
}
