#include <stdio.h>
#include <string.h>

// Riley Lozon
// 110162976
// 2025-05-28

void bpstrcheck(char* string);
char pop(char* stack, int* stacktop);
int push(char* stack, char c, int* stacktop);

int main(void) {
  bpstrcheck("((()))(");
  bpstrcheck("))((");
  bpstrcheck("(())()");
}

void bpstrcheck(char* string) {
  int stacktop = 0;
  char stack[strlen(string)];
  
  for (int i = 0; i < strlen(string); i++) {
    switch (string[i]) {
      case '(':
        push(stack, '(', &stacktop);
        break;
      case ')':
        if (stacktop == 0) {
          printf("Not balanced - bad order/extra )\n");
          return;
        }
        pop(stack, &stacktop);
        break;
    }
  }
  
  if (stacktop == 0) {
    printf("Balanced\n");
    return;
  }
  printf("Not Balanced - extra (\n");
  return;
}

char pop(char* stack, int* stacktop) {
  char temp;
  
  if (*stacktop == 0) {
    return '\0';
  }
  
  *stacktop -= 1;
  temp = stack[*stacktop + 1];
  stack[*stacktop + 1] = '\0';
  return temp;
}

int push(char* stack, char c, int* stacktop) {
  if (*stacktop == strlen(stack) - 1) {
    printf("\e[31mCould not push to stack, stack is full!\e[0m\n");
    return 1;
  }
  
  *stacktop += 1;
  stack[*stacktop] = c;
  return 0;
}
