#include <iostream>
#include <vector>

using namespace std;

class Game {
  private:
    Board board;
    int playerOne;
    int playerTwo;
  
  public:
    Board getBoard(){
      return board;
    }

};


typedef struct {
  int board[3][3];
  int squaresLeft;
} Game;


class Board {
  private:
    int board[3][3];
    int squaresLeft;
    std::stack<int> moveHistory; // for LIFO undo/redo operation

  public:
    bool setSquare(int row, int col, int val){
      board[row][col] = val;
      moveHistory.push(row*3 + col);
      squaresLeft--;
    }

    void undoMove(){
      int point = moveHistory.top();
      moveHistory.pop();
      int row = point / 3;
      int col = point % 3;
      board[row][col] = 0; // reset the square to 0 (no move)
      squaresLeft++;
    }

    int getSquaresLeft(){
      return squaresLeft;
    }
    
};




int getScore(int board[3][3], int player) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 10;
        if (board[i][0] == -player && board[i][1] == -player && board[i][2] == -player)
            return -10;
    }
    
    // Check columns (same pattern)
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 10;
        if (board[0][i] == -player && board[1][i] == -player && board[2][i] == -player)
            return -10;
    }
    
    // Check diagonals (same pattern)
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 10;
    if (board[0][0] == -player && board[1][1] == -player && board[2][2] == -player) return -10;
    
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return 10;
    if (board[0][2] == -player && board[1][1] == -player && board[2][0] == -player) return -10;
    
    return 0;
}

/*
input: a 3x3 tictactoe board, and a boolean describing whether or not you are the maximizing player
output: the board score after choosing the minimax move
if it's the opponents' turn, then maximize is false
*/
int minimax(Game game, bool maximize, int player){
  int score = getScore(game.board, player); // 10 = win, -10 = loss, 0 = draw
  if (abs(score) == 10 || game.squaresLeft == 0) return score; // a player has won the game or no moves left

  int bestScore;
  if (maximize){
    bestScore = INT_MIN;
    for (int i = 0; i < 3; i++){
      for (int j = 0; j < 3; j++){
        if (game.board[i][j] == 0){
          game.board[i][j] = player;
          game.squaresLeft--;
          bestScore = max(bestScore, minimax(game, false, player)); // maximize the minimum score
          game.board[i][j] = 0;
          game.squaresLeft++;
        }
      }
    }
  } else{
    bestScore = INT_MAX;
    for (int i = 0; i < 3; i++){
      for (int j = 0; j < 3; j++){
        if (game.board[i][j] == 0){
          game.board[i][j] = -player;
          game.squaresLeft--;
          bestScore = min(bestScore, minimax(game, true, player)); // opponent tries to minimize the best score that the person can get
          game.board[i][j] = 0;
          game.squaresLeft++;
        }
      }
    }
  }
  
  return bestScore;
}

// returns a vector (r,c) that represent the row column of the move that minimizes the maximum score
vector<int> calculateMove(Game game, int player){
  vector<int> bestMove;
  int bestScore = -100000; 

  for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
      if (game.board[i][j] == 0){
        game.board[i][j] = player; // play the move from the player's perspective
        game.squaresLeft--;
        vector<int> move = {i,j}; 
        int score = minimax(game, false, player);
        if (score > bestScore){
          bestMove = move;
          bestScore = score;
        }
        game.board[i][j] = 0;
        game.squaresLeft++;
      } 
    }
  }
  
  std::cout << "Playing: " << bestMove[0] << ", " << bestMove[1] << " results in " << bestScore << " score." << std::endl;

  return bestMove;
}


void printBoard(int board[3][3]){
  for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
      if (board[i][j] == 1) std::cout << " X ";
      else if (board[i][j] == -1) std::cout << " O ";
      else std::cout << " ▢ ";
    }
    std::cout << std::endl;
  }

}

int main(void){

  int board[3][3] = {
    {0,0,0},
    {0,0,0},
    {0,0,0}
  };

  Game game = {{{0,0,0},{0,0,0},{0,0,0}}, 9};

  int turn = 1;
  int moves = 0;
  int score;

  
  while((abs(score = getScore(game.board, 1)) != 10) && moves < 9){
    printBoard(game.board);
    int row, col;
    if (turn == 1){
      std::cout << "X to move: ";
      std::cin >> row >> col;
      while (game.board[row][col] != 0){
        std::cout << "Cannot make this move.\nX to move: ";
        std::cin >> row >> col;
        std::cout << std::endl;
      }
      game.board[row][col] = 1;
      std::cout << std::endl;
    } else{
      std::vector<int> move = calculateMove(game, -1);
      std::cout << "Computer plays: " << move[0] << ", " << move[1] << std::endl;
      game.board[move[0]][move[1]] = -1;
      std::cout << std::endl;
    }

    game.squaresLeft--;
    turn *= -1;
    moves++;
  }
  printBoard(game.board);
  



  return 0;
}
