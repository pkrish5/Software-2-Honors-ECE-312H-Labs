#include "Recursion.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/* Return the sum of the elements in array x[]
 * there are n elements in x[] (x[0].. x[n-1])
 * solve the problem recursively and
 * use an "n-1" type of decomposition
 *
 * NOTE: This function will NOT be graded and is merely provided for practice.
 */
int sumNums1(int x[], int n, int *calls) {
  *calls += 1;
  if(n <= 0){
    return 0;
  }
  return x[n-1] + sumNums1(x, n-1, calls);
}

/*
 * Return the sum of the elements in array x[]
 * there are n elements in x[] (x[0].. x[n-1])
 * n may be either odd or even
 * solve the problem recursively and
 * use an "n/2" type of decomposition
 *
 * NOTE: This function will NOT be graded and is merely provided for practice.
 */
int sumNums2(int x[], int n, int *calls) {
  *calls += 1;
  if (n <= 0) {
    return 0;
  }
  if (n == 1) {
    return x[0];
  }
  int mid = n / 2;
  int top = sumNums2(x, mid, calls);
  int end = sumNums2(x + mid, n - mid, calls);
  
  return top + end;

}

/*
 * Write a recursive function that revereses a positive n-digit integer x.
 * For example, if x = 12345, the function should return 54321.
 * Hint: use pow() from math.h
 */
int reverse(int x, int n, int *calls) {
  *calls += 1;
  if (n <= 1) {
    return x;
  }
  int RightDigit = x % 10;
  int Other =  x / 10;
  return RightDigit * pow(10, n-1) + reverse(Other, n-1, calls);
}

/*
 * Given a linked list, remove all nodes that contain the character val
 * Don't forget to free memory for any nodes you remove
*/
Node* remove_nodes(Node* head, char val, int* calls) {
  *calls += 1;
  // Base Case
  if (head == NULL) {
    return NULL;
  }
  
  head->next = remove_nodes(head->next, val, calls);
  if (head->data == val) {
    Node* next_node = head->next;
    // Free Head
    free(head);
    return next_node;
  }
    return head;
}

/* You are given a list of item weights that represent the weight of the ith
 * index item You are also given a maximum weight that your bag can hold.
 * Return the total weight of the subset of items that maximize the total weight
 * of the bag without going over the maximum weight
 */
int knapsack(int weights[], int n, int max_weight, int *calls) {
  *calls += 1;
  if(n == 0 || max_weight == 0) return 0;
  if(weights[0] > max_weight){
    return knapsack( weights+1 , n - 1 , max_weight, calls);
  } else {

int add = weights[0] + knapsack( weights+1 , n - 1 , max_weight - weights[0], calls);
int dontadd = knapsack( weights+1 , n - 1 , max_weight, calls);

if(add > dontadd){
  return add;
} else {
  return dontadd;
}
}
}

// Given a binary tree, return the weight of the least weight path (the path
// With the smallest sum of node values)
int least_weight_path(BinaryNode *root, int *calls) {
  *calls += 1;
  if(root == NULL) return 0;
  if (root->left == NULL && root->right == NULL) {
    return root->data; 
  }
  if (root->left == NULL) {
    return root->data + least_weight_path(root->right, calls);
  }
  if (root->right == NULL) {
    return root->data + least_weight_path(root->left, calls);
  }

  int left = root->data + least_weight_path(root->left,  calls);
  int right = root->data + least_weight_path(root->right,  calls);
  if(left < right){
    return left;
  }else{
    return right;
  }
  
}

bool is_win(char board[3][3], char player) {
  for(int i = 0; i< 3; i++){ // Checking Vertical Cols 
    if(board[1][i] == player && board[2][i] == player && board[0][i] == player)
    return true;
  }
  for(int j = 0; j< 3; j++){ // Checking Horizontal Rows 
    if(board[j][0] == player && board[j][1] == player && board[j][2] == player)
    return true;
  }

  if(board[0][0] == player && board[1][1] == player && board[2][2] == player)
  return true;

  if(board[2][0] == player && board[1][1] == player && board[0][2] == player)
  return true;

  return false;
}
bool is_full(char board[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        return false;
      }
    }
  }
  return true;
}
/*
 * Given a tic-tac-toe board, return a Record struct that contains the number of
 * ways that X can win, the number of ways that O can win, and the number of
 * draws from the current board position.
 * The possible values of the board are 'X', 'O', and ' ' (space character for empty)
 */
Record tic_tac_toe(char board[3][3], bool is_x_turn, int *calls) {
  *calls += 1;
   Record game = {0, 0, 0};
   char turn;
  // Base Cases
  if(is_win(board, 'X')){
    game.x_wins = 1;
    return game;
  }
  if(is_win(board, 'O')){
    game.o_wins = 1;
    return game;
  }
  if (is_full(board)) {
    game.draws = 1;
    return game;
  }

  if(is_x_turn){
    turn = 'X';
  } else {
    turn = 'O';
  }
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = turn;
        Record nextgame = tic_tac_toe(board, !is_x_turn, calls);
        // Incrementing the total gmae wins/draws with the nextgame
        game.x_wins += nextgame.x_wins;
        game.o_wins += nextgame.o_wins;
        game.draws += nextgame.draws;
        
        // Reverse the move
        board[i][j] = ' ';
      }
    }
  }
  
  return game;
}
