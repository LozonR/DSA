#include <stdio.h>

/*
    STEP 1 : r <- m % n
    STEP 2 : IF r != 0, m = n, n = r, GOTO STEP 1
    STEP 3 : RETURN n

    TIME COMPLEXITY : O(log(min(m, n)))
*/

unsigned int gcd(unsigned int m, unsigned int n);

int main(void) {
  unsigned int a, b;
  printf("Enter the first number: ");
  scanf("%du", &a);
  printf("Enter the second number: ");
  scanf("%du", &b);
  printf("gcd(%d, %d) = %d\n", a, b, gcd(a, b));
}

unsigned int gcd(unsigned int m, unsigned int n) {
  unsigned int r = m % n;
  while (r != 0) {
    m = n;
    n = r;
    r = m % n;
  }
  return n;
}
