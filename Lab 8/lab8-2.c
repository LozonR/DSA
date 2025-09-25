#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

typedef struct node {
  int key;
  struct node* left;
  struct node* right;
  struct node* parent;
} treeNode;

int childrenPerNode[3] = {0, 0, 0}; // [2 children, 1 child, leaf nodes]

void addNode(treeNode*, treeNode*, int);
treeNode* tralloc(void); // tree alloc portmantaneau
void preOrderCount(treeNode*);
void postOrderFree(treeNode*);

int main(void) {
  FILE* filePtr = fopen("inputList.txt", "r");
  treeNode* root = tralloc();
  fscanf(filePtr, "%d", &(root -> key));
  for (int i = 0; i < SIZE; i++) {
    int number;
    fscanf(filePtr, "%d", &number);
    addNode(root, NULL, number);
  }

  preOrderCount(root);
  printf("\n");

  printf("Leaves: %d\nFull Nodes: %d\n1-Child Nodes: %d\n", childrenPerNode[2], childrenPerNode[0], childrenPerNode[1]);

  postOrderFree(root);  
}


void addNode(treeNode* location, treeNode* parent, int key) {
  if (location == NULL) {
    location = tralloc();
    location -> key = key;
    location -> parent = parent;
    if (key < parent -> key) parent -> left = location;
    if (key > parent -> key) parent -> right = location;
  }
  else if (key < location -> key) {
    addNode(location -> left, location, key);
  }
  else if (key > location -> key) {
    addNode(location -> right, location, key);
  }
  else {
    return;
  }
}

treeNode* tralloc(void) {
  treeNode* node = (treeNode*)malloc(sizeof(treeNode));
  node -> key = 0;
  node -> left = NULL;
  node -> right = NULL;
  node -> parent = NULL;
  return node;
}

void preOrderCount(treeNode* root) {
  if (root == NULL) {
    return;
  }
  
  if (root -> left == NULL && root -> right == NULL) {
    childrenPerNode[0] += 1;
  }
  else if (root -> left == NULL || root -> right == NULL) {
    childrenPerNode[1] += 1;
  }
  else {
    childrenPerNode[2] += 1;
  }

  printf("%d ", root -> key);
  preOrderCount(root -> left);
  preOrderCount(root -> right);
}

void postOrderFree(treeNode* root) {
  if (root == NULL) {
    return;
  }
  
  postOrderFree(root -> left);
  postOrderFree(root -> right);

  free(root);
}
