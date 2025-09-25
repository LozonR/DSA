#include <stdio.h>
#include <stdlib.h>

#define NUM_DENOMINATIONS 4

const int DENOMINATION_VALS[NUM_DENOMINATIONS] = {1, 5, 10, 25};

typedef struct rtn {
  int* minCoinsUsed;
  int* lastCoinUsed;
} rtn_t;

rtn_t* minCoinsChange(rtn_t* output, int changeAmount);

int main() {
  int changeAmount;
  printf("Enter amount of change: ");
  scanf("%d", &changeAmount);
  changeAmount += 1;

  while (changeAmount < 2) {
    printf("Please enter a positive amount of change: ");
    scanf("%d", &changeAmount);
    changeAmount += 1;
  }

  int* minCoin = (int*)calloc(changeAmount, sizeof(int));
  int* lastCoin = (int*)calloc(changeAmount, sizeof(int));
  
  rtn_t* output = (rtn_t*)malloc(sizeof(minCoin) + sizeof(lastCoin));

  output -> minCoinsUsed = minCoin;
  output -> lastCoinUsed = lastCoin;

  minCoinsChange(output, changeAmount);

  printf("#Coins Used: %d\n", output -> minCoinsUsed[changeAmount - 1]);

  printf("Denominations: ");

  int index = changeAmount - 1;
  for (int i = 0; i < output -> minCoinsUsed[changeAmount - 1]; i++) {
    printf("%d", output -> lastCoinUsed[index]);
    index -= output -> lastCoinUsed[index];
    if (i != output -> minCoinsUsed[changeAmount - 1] - 1) printf(" + ");
  }
  printf("\n");


  free(output);
  free(lastCoin);
  free(minCoin);
}

rtn_t* minCoinsChange(rtn_t* output, int changeAmount) {
  int cents = 1;
  while (cents < changeAmount) {
    int minCoins = cents;
    int newCoin = 1;
    for (int j = 1; j < NUM_DENOMINATIONS; j++) {
      if (DENOMINATION_VALS[j] <= cents) {
        if (output -> minCoinsUsed[cents - DENOMINATION_VALS[j]] + 1 < minCoins) {
          minCoins = output -> minCoinsUsed[cents - DENOMINATION_VALS[j]] + 1;
          newCoin = DENOMINATION_VALS[j];
        }
      }
    }
    output -> minCoinsUsed[cents] = minCoins;
    output -> lastCoinUsed[cents] = newCoin;
    cents += 1;
  }
  return output;
}

