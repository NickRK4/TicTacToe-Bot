#include <iostream>
#include <vector>

using namespace std;

#define X 1
#define O -1

enum class Type { ROBOT, HUMAN };

// Controller
// Game is responsible for controlling which player moves
class Game {
  public:
    int turn; // 1 == one, -1 == two
  private:
    Player* player1;
    Player* player2;
    Board board;
    View view;
    int squaresLeft;
    std::stack<int> moveHistory; // for LIFO undo/redo operation
  
  public:
    Game(){
      turn = 1; // player 1 goes first
      squaresLeft = 9;
    }

    bool makeMove(int row, int col, Player player){
      board.setSquare(row, col, player.getValue());
      squaresLeft--;
      turn *= -1;
    }

    int getSquare(int row, int col){
      return board.getSquare(row, col);
    }


    void undoMove(){
      int point = moveHistory.top();
      moveHistory.pop();
      int row = point / 3;
      int col = point % 3;
      board.setSquare(row, col, 0);
      squaresLeft++;
    }

    int getSquaresLeft(){
      return squaresLeft;
    }



};

// View (overkill, but for sake of consistency)
class View {
  Board board; // the view displays the model

  public:
    void printBoard(){
      for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
          if (board.getSquare(i,j) == X) std::cout << " X ";
          else if (board.getSquare(i,j) == O) std::cout << " O ";
          else std::cout << " ▢ ";
        }
        std::cout << std::endl;
      }
    }

    // communicates with the controller directly
    bool makeMove(Game game, int row, int col, Player player){
      game.makeMove(row, col, player);
    }

    bool gameOver(Game game){
      return game.getSquaresLeft() <= 0;
    }
    
    void solicitMove(Player* player, Game controller){
      // if player is a player, then prompt the user for their move (row, col) format
      // if the player is a robot, then play automatically, but know whether they are naughts or crosses
      if (player->getPlayerType() == Type::HUMAN){
        int row, col;
        std::cout << "Where would you like to move? (row, col): ";
        std::cin >> row, col;
        std::cout << std::endl;
        makeMove(controller, row, col, *player);
      } else {
        std::cout << "Robot's move:" << std::endl;
        std::vector<int> robotMove = player->calculateMove();
        int row = robotMove[0], col = robotMove[1];
        makeMove(controller, row, col, *player);
      }
    }

    int getScore(Player player){
      return board.getScore(player);
    }
};


// Model 
class Board {
  private:
    int board[3][3];
    int squaresLeft;

  public:
    bool setSquare(int row, int col, int val){
      board[row][col] = val;
    }

    int getSquare(int row, int col){
      return board[row][col];
    }

    // returns the score from Player's perspective
    int getScore(Player p) {
      int player = p.getValue();
      for (int i = 0; i < 3; i++) {
          if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
              return 10;
          if (board[i][0] == -player && board[i][1] == -player && board[i][2] == -player)
              return -10;
      }
    
      for (int i = 0; i < 3; i++) {
          if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
              return 10;
          if (board[0][i] == -player && board[1][i] == -player && board[2][i] == -player)
              return -10;
      }
    
      if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 10;
      if (board[0][0] == -player && board[1][1] == -player && board[2][2] == -player) return -10;
      
      if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 10;
      if (board[0][0] == -player && board[1][1] == -player && board[2][2] == -player) return -10;
      
      return 0;
    }
    
};


class Player {
  private:
    int value; // either a cross, or naught
    Type playerType;
  /*
  input: a 3x3 tictactoe board, and a boolean describing whether or not you are the maximizing player
  output: the board score after choosing the minimax move
  if it's the opponents' turn, then maximize is false
  */
  public:
    Player(int value){
      this->value = value;
    }
    Player();
    
    int getValue(){
      return value;
    }
    
    void setValue(int val){
      this->value = val;
    }

    Type getPlayerType(){
      return playerType;
    }

    void setPlayerType(Type type){
      playerType = type;
    }


    int minimax(View view, bool maximize, int player)
    {
      int score = view.getScore(*this);
      if (abs(score) == 10 || view.gameOver())
        return score; // a player has won the game or no moves left

      int bestScore;
      if (maximize)
      {
        bestScore = INT_MIN;
        for (int i = 0; i < 3; i++)
        {
          for (int j = 0; j < 3; j++)
          {
            if (game.board[i][j] == 0)
            {
              game.board[i][j] = player;
              game.squaresLeft--;
              bestScore = max(bestScore, minimax(game, false, player)); // maximize the minimum score
              game.board[i][j] = 0;
              game.squaresLeft++;
            }
          }
        }
      }
      else
      {
        bestScore = INT_MAX;
        for (int i = 0; i < 3; i++)
        {
          for (int j = 0; j < 3; j++)
          {
            if (game.board[i][j] == 0)
            {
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
    vector<int> calculateMove(Game game, int player)
    {
      vector<int> bestMove;
      int bestScore = INT_MIN;
      for (int i = 0; i < 3; i++)
      {
        for (int j = 0; j < 3; j++)
        {
          if (game.board[i][j] == 0)
          {
            game.board[i][j] = player; // play the move from the player's perspective
            game.squaresLeft--;
            vector<int> move = {i, j};
            int score = minimax(game, false, player);
            if (score > bestScore)
            {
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
};




int main(void){

  Game game;
  View view;
  
  std::cout << "Welcome, would you like to be X (1) or O (2)?" << std::endl;
  int response;
  std::cin >> response;
  
  Player* playerOne = new Player(X);
  Player* playerTwo = new Player(O);

  if (response == 1){
    playerOne->setPlayerType(Type::HUMAN); // X is human, O is robot
    playerTwo->setPlayerType(Type::ROBOT);
  } else{
    playerOne->setPlayerType(Type::ROBOT); // X is robot, O is human
    playerTwo->setPlayerType(Type::HUMAN);
  }

  while (game.getSquaresLeft() > 0){
    view.printBoard();
    // Crosses always go first
    if (game.turn == X){
      view.solicitMove(playerOne, game);
    } else{
      view.solicitMove(playerTwo, game);
    }
  }

  return 0;
}
