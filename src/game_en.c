#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

// 13 rows and 7 columns
#define ROWS 13
#define COLS 7

// Global game variables
int won = 0;           // Determines if someone has won
int turn = 0;          // Determines turns between player 1 and player 2
int direction;         // Determines the direction of a move
int amount;            // Determines the number of squares moved
int valid = 1;         // Determines if a move is valid
int row = 12;          // Piece position on the Y axis
int col = 3;           // Piece position on the X axis

char board[ROWS][COLS] = {
    {' ', ' ', ' ', 'A', ' ', ' ', ' '},
    {' ', ' ', 'O', ' ', 'O', ' ', ' '},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {'O', ' ', 'O', ' ', 'O', ' ', 'O'},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {'O', ' ', 'O', ' ', 'O', ' ', 'O'},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {'O', ' ', 'O', ' ', 'O', ' ', 'O'},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {'O', ' ', 'O', ' ', 'O', ' ', 'O'},
    {' ', 'O', ' ', 'O', ' ', 'O', ' '},
    {' ', ' ', 'O', ' ', 'O', ' ', ' '},
    {' ', ' ', ' ', 'S', ' ', ' ', ' '}
};

// Function to print the board
void printBoard() {
  printf("\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

int main() {
  int option;
  printBoard();
  printf("Press 1 to play with someone or 2 to play against the machine:\n");
  scanf("%d", &option);

  if (option == 1) {
    printf("\nTo move the piece you must enter 2 elements: a direction (1: left 2: straight 3: right) and a number corresponding to the number of squares to move\n");
    board[12][3] = 'X';

    int currentPlayer = 1;
    while (won == 0) {
      if (turn % 2 == 0) {
        currentPlayer = 1;
      } else {
        currentPlayer = 2; // Indicates which player plays this turn
      }

      printBoard();
      printf("Player %d's turn:\n", currentPlayer);
      direction = 0;
      amount = 0;
      scanf("%d %d", &direction, &amount);

      // Validate board boundaries
      if (col < 2) {
        if (direction == 1) {
          if (0 > col - amount) {
            valid = 0;
          }
        }
      }

      if (col > 4) {
        if (direction == 3) {
          if (6 < col + amount) {
            valid = 0;
          }
        }
      }

      if (amount < 1 || amount > 2 || direction < 1 || direction > 3) {
        valid = 0;
      }

      // Check if the destination square is valid
      if (direction == 1) {
        row = row - amount;
        col = col - amount;
        if (board[row][col] == ' ') {
          valid = 0;
          col = col + amount;
          row = row + amount;
        } else {
          col = col + amount;
          row = row + amount;
        }
      }

      if (direction == 3) {
        col = col + amount;
        row = row + amount;
        if (board[row][col] == ' ') {
          if (col != 6) {
            valid = 0;
          }
          col = col - amount;
          row = row - amount;
        } else {
          col = col - amount;
          row = row - amount;
        }
      }

      if (direction == 2) {
        amount = amount * 2;
        row = row - amount;
        if (board[row][col] == ' ') {
          valid = 0;
          row = row + amount;
          amount = amount / 2;
        } else {
          row = row + amount;
          amount = amount / 2;
        }
      }

      // Execute the move if valid
      if (valid == 1) {
        if (direction == 1) {
          board[row][col] = 'O';
          row = row - amount;
          col = col - amount;
          board[row][col] = 'X';
        }

        if (direction == 3) {
          board[row][col] = 'O';
          row = row - amount;
          col = col + amount;
          board[row][col] = 'X';
        }

        if (direction == 2) {
          board[row][col] = 'O';
          amount = amount * 2;
          row = row - amount;
          board[row][col] = 'X';
        }

        turn++;
        if (board[0][3] == 'X') {
          won = 1;
        }
      } else {
        printf("Error: invalid move.\n");
        board[row][col] = 'X';
        valid = 1;
        direction = 0;
        amount = 0;
      }
      valid = 1;
    }
    printBoard();
    printf("\nPlayer %d wins!\n", currentPlayer);

  } else {
    printf("\nTo move the piece you must enter 2 elements: a direction (1: left 2: straight 3: right) and a number corresponding to the number of squares to move\n");
    board[12][3] = 'X';

    while (won == 0) {
      printBoard();
      printf("Player's turn:\n");
      direction = 0;
      amount = 0;
      scanf("%d %d", &direction, &amount);

      // Validate board boundaries
      if (col < 2) {
        if (direction == 1) {
          if (0 > col - amount) {
            valid = 0;
          }
        }
      }

      if (col > 4) {
        if (direction == 3) {
          if (6 < col + amount) {
            valid = 0;
          }
        }
      }

      if (amount < 1 || amount > 2 || direction < 1 || direction > 3) {
        valid = 0;
      }

      // Check if the destination square is valid
      if (direction == 1) {
        row = row - amount;
        col = col - amount;
        if (board[row][col] == ' ') {
          valid = 0;
          col = col + amount;
          row = row + amount;
        } else {
          col = col + amount;
          row = row + amount;
        }
      }

      if (direction == 3) {
        col = col + amount;
        row = row + amount;
        if (board[row][col] == ' ') {
          if (col != 6) {
            valid = 0;
          }
          col = col - amount;
          row = row - amount;
        } else {
          col = col - amount;
          row = row - amount;
        }
      }

      if (direction == 2) {
        amount = amount * 2;
        row = row - amount;
        if (board[row][col] == ' ') {
          valid = 0;
          row = row + amount;
          amount = amount / 2;
        } else {
          row = row + amount;
          amount = amount / 2;
        }
      }

      // Execute the player's move if valid
      if (valid == 1) {
        if (direction == 1) {
          board[row][col] = 'O';
          row = row - amount;
          col = col - amount;
          board[row][col] = 'X';
        }

        if (direction == 3) {
          board[row][col] = 'O';
          row = row - amount;
          col = col + amount;
          board[row][col] = 'X';
        }

        if (direction == 2) {
          board[row][col] = 'O';
          amount = amount * 2;
          row = row - amount;
          board[row][col] = 'X';
        }
      } else {
        printf("Error: invalid move.\n");
        board[row][col] = 'X';
        direction = 0;
        amount = 0;
      }

      // AI's turn
      if (valid == 1) {
        printBoard();
        printf("AI's turn:\n");

        srand(time(NULL));

        // Find the best move among the 6 possible combinations
        int bestDir = -1, bestAmt = -1;
        int bestScore = 9999;
        int numBest = 0;

        for (int d = 1; d <= 3; d++) {
          for (int a = 1; a <= 2; a++) {
            int nr = row, nc = col;

            // Calculate destination position
            if (d == 1) {
              nr = row - a;
              nc = col - a;
            } else if (d == 2) {
              nr = row - a * 2;
              nc = col;
            } else if (d == 3) {
              nr = row - a;
              nc = col + a;
            }

            // Validate board boundaries
            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) {
              continue;
            }

            // Validate destination is a playable square
            if (board[nr][nc] == ' ') {
              continue;
            }

            // Score: distance to goal (0,3), lower is better
            int score = nr + abs(nc - 3);

            if (score < bestScore) {
              bestScore = score;
              bestDir = d;
              bestAmt = a;
              numBest = 1;
            } else if (score == bestScore) {
              numBest++;
              // Randomly pick among ties
              if (rand() % numBest == 0) {
                bestDir = d;
                bestAmt = a;
              }
            }
          }
        }

        // Execute AI's move
        if (bestDir != -1) {
          board[row][col] = 'O';
          if (bestDir == 1) {
            row = row - bestAmt;
            col = col - bestAmt;
          } else if (bestDir == 2) {
            row = row - bestAmt * 2;
          } else if (bestDir == 3) {
            row = row - bestAmt;
            col = col + bestAmt;
          }
          board[row][col] = 'X';
          printf("AI moves: direction %d, amount %d\n", bestDir, bestAmt);
        } else {
          printf("Error: AI cannot move.\n");
        }
        valid = 1;
      }

      // Check if someone has won
      if (board[0][3] == 'X') {
        won = 1;
      }
      valid = 1;
    }

    printBoard();
    if (turn % 2 == 0) {
      printf("\nThe player wins!\n");
    } else {
      printf("\nThe AI wins!\n");
    }
  }

  return 0;
}
