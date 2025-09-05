#include <iostream>
#include <vector>
#include <stack>
#include <climits>

#define X 1
#define O -1

enum class Type { ROBOT, HUMAN };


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
    Player(int value) : value(value) {}
    Player() : value(0) {}
    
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
};


// Model 
// Responsible for game logic and board operations, self-contained
class Board {
  private:
    int board[3][3];
    int squaresLeft = 9;
    std::stack<int> moveHistory; // for LIFO undo/redo operation
    int mover = 1; // first mover is the cross


  public:
    Board(){
      for (int i = 0; i < 3; i++){
        for (int j = 0 ; j < 3; j++){
          board[i][j] = 0;
        }
      }
    }

    int getSquaresLeft(){
      return squaresLeft;
    }

    int getMover(){
      return mover;
    }

    bool isOver(){
      return squaresLeft <= 0;
    }

    // ** VERY IMPORTANT FUNCTION **
    bool makeMove(int row, int col, int val){
      board[row][col] = val;
      squaresLeft--;
      mover *= -1;
      moveHistory.push(row*3 + col);
      return 1;
    }

    int getSquare(int row, int col){
      return board[row][col];
    }

    void undoMove(){
      int point = moveHistory.top();
      moveHistory.pop();
      int row = point / 3;
      int col = point % 3;
      board[row][col] = 0;
      squaresLeft++;
      mover *= -1;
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

     int minimax(bool maximize, Player player)
    {
      int score = getScore(player);
      if (abs(score) == 10 || isOver()){
        return score; // a player has won the game or no moves left
      }

      int bestScore;
      if (maximize)
      {
        bestScore = INT_MIN;
        for (int i = 0; i < 3; i++)
        {
          for (int j = 0; j < 3; j++)
          {
            if (getSquare(i, j) == 0)
            {
              makeMove(i, j, player.getValue());
              bestScore = std::max(bestScore, minimax(false, player));
              undoMove();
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
            if (getSquare(i,j) == 0)
            {
              makeMove(i, j, -player.getValue());
              bestScore = std::min(bestScore, minimax(true, player));
              undoMove();
            }
          }
        }
      }

      return bestScore;
    }

    // returns a vector (r,c) that represent the row column of the move that minimizes the maximum score
    std::vector<int> calculateMove(Player player)
    {
      // if player is cross, then they will try to maximize THEIR minimum score
      // if the player is naughts, then they will try to minimize YOUR maximum score
      std::vector<int> bestMove;
      int bestScore = INT_MIN;
      for (int i = 0; i < 3; i++)
      {
        for (int j = 0; j < 3; j++)
        {
          if (getSquare(i,j) == 0)
          {
            makeMove(i, j, player.getValue());
            std::vector<int> move = {i, j};

            int score;
            if (player.getValue() == X){
              // player will try to maximize their minimum score
              score = minimax(true, player);
            } else{
              // player will try to minimize the best score that you can get
              score = minimax(false, player);
            }
            
            if (score > bestScore)
            {
              bestMove = move;
              bestScore = score;
            }
            undoMove();
          }
        }
      }

      std::cout << "Playing: " << bestMove[0] << ", " << bestMove[1] << " results in " << bestScore << " score." << std::endl;

      return bestMove;
    }
    
};


// Controller
// Game is responsible for controlling which player moves
class GameController {
  private:
    Board board;

  public:
    GameController(Board board) : board(board) {
      std::cout << "You have called the constructor" << std::endl;
    }

    bool gameOver(){
      return board.isOver();
    }

    // returns the board associated with the game / controller
    Board getBoard(){
        return board;
    }

    bool makeMove(int row, int col, Player player){
      board.makeMove(row, col, player.getValue());
      return 1;
    }

    bool undoMove(){
      board.undoMove();
      return 1;
    }

    int getSquare(int row, int col){
      return board.getSquare(row, col);
    }

    void runMinimax(Player player){
      std::vector<int> move = board.calculateMove(player);
      int row = move[0], col = move[1];
      board.makeMove(row, col, player.getValue());
    }

};


// View (overkill, but for sake of completion)
class View {
  GameController& game;

  public:
    View(GameController& gc) : game(gc) {}

    void printBoard(){
      for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
          if (game.getSquare(i,j) == X) std::cout << " X ";
          else if (game.getSquare(i,j) == O) std::cout << " O ";
          else std::cout << " ▢ ";
        }
        std::cout << std::endl;
      }
    }

    
    void solicitMove(Player* player){
      // if the player is a robot, then play automatically, but know whether they are naughts or crosses
      // if player is a player, then prompt the user for their move (row, col) format
      if (player->getPlayerType() == Type::HUMAN){
        int row, col;
        std::cout << "Where would you like to move? (row, col): ";
        std::cin >> row >> col;
        std::cout << std::endl;
        game.makeMove(row, col, *player);
      } else {
        // send the move request to the controller
        game.runMinimax(*player);
      }
    }

    void init(){
      std::cout << "Welcome, would you like to be X (1) or O (2)?" << std::endl;
      int response;
      std::cin >> response;
      
      Player player1(X);
      Player player2(O);

      // player wants to be X
      if (response == 1) {
        player1.setPlayerType(Type::HUMAN);
        player2.setPlayerType(Type::ROBOT);
      } else{
        player1.setPlayerType(Type::ROBOT);
        player2.setPlayerType(Type::HUMAN);
      }

      while (!game.gameOver()){
        printBoard();
        if (game.getBoard().getMover() == X){
          solicitMove(&player1);
        } else{
          solicitMove(&player2);
        }
      }


    }

};



// human as cross can play as usual
// robot as cross is trying to MAXIMIZE "their" minimum score, i.e. their score if you play perfectly
// robot as naught is trying to MINIMIZE "your" maximum score






int main(void){
  Board board;
  GameController controller(board);
  View view(controller);

  view.init();


  return 0;
}
