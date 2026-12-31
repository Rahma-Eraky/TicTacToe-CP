#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

enum Difficulty { EASY, HARD };

class Board {
private:
    vector<vector<char>> grid;
    const int size;

public:
    Board(int size = 3);
    void display() const;
    bool isValidMove(int row, int col) const;
    bool makeMove(int row, int col, char symbol);
    bool checkWin(char symbol) const;
    bool isFull() const;
    char getCell(int row, int col) const;
    void reset();
    int getSize() const;
};

class Player {
private:
    string name;
    char symbol;

public:
    Player(const string& name, char symbol);
    virtual ~Player();
    string getName() const;
    char getSymbol() const;
    void setName(const string& name);
    virtual void getMove(int& row, int& col) = 0;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(const string& name, char symbol);
    void getMove(int& row, int& col) override;
};

class AIPlayer : public Player {
private:
    Difficulty difficulty;
    int minimax(const Board& board, bool isMaximizing) const;

public:
    AIPlayer(const string& name, char symbol, Difficulty difficulty);
    void getMove(int& row, int& col) override;
    void setDifficulty(Difficulty newDifficulty);
    void getRandomMove(const Board& board, int& row, int& col) const;
    void getBestMove(Board& board, int& row, int& col) const;
    int evaluateBoard(const Board& board) const;
};

class Game {
private:
    Board board;
    Player* player1;
    Player* player2;
    Player* currentPlayer;
    Player* winner;
    bool exitRequested;
    void playRound();

public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    void start();
    void showMenu();
    void setupPvP();
    void setupPvC(Difficulty difficulty);
    void switchPlayer();
    void handleHumanMove(Player* player);
    void handleAIMove(AIPlayer* aiPlayer);
    bool checkGameEnd();
    void displayResult() const;
    void reset();
};

// --- START: MEMBER 1 (Board Core) ---

// --- END: MEMBER 1 (Board Core) ---

// --- START: MEMBER 2 (Win Check & Players) ---

// --- END: MEMBER 2 (Win Check & Players) ---

// --- START: MEMBER 3 (Human Input & Setup) ---

// --- END: MEMBER 3 (Human Input & Setup) ---

// --- START: MEMBER 4 (Game Flow) ---

// --- END: MEMBER 4 (Game Flow) ---

// --- START: MEMBER 5 (AI / Minimax) ---
AIPlayer::AIPlayer(const string& name, char symbol, Difficulty difficulty)
    : Player(name, symbol), difficulty(difficulty) {
}.
void AIPlayer::getMove(int& row, int& col) {
    row = -1;                                      
    col = -1;
}

void AIPlayer::setDifficulty(Difficulty newDifficulty) {
    difficulty = newDifficulty;                     
}

void AIPlayer::getRandomMove(const Board& board, int& row, int& col) const {
    vector<pair<int, int>> emptyCells;             

    for (int r = 0; r < board.getSize(); r++) {    
        for (int c = 0; c < board.getSize(); c++) { 
            if (board.isValidMove(r, c)) {          
                emptyCells.push_back(make_pair(r, c)); 
            }
        }
    }

    if (emptyCells.empty()) {
        row = -1;                                  
        col = -1;
        return;
    }

    int index = rand() % static_cast<int>(emptyCells.size()); 
    row = emptyCells[index].first;                 
    col = emptyCells[index].second;                

void AIPlayer::getBestMove(Board& board, int& row, int& col) const {
    int bestScore = -1000;                         
    row = -1;                                       
    col = -1;

    for (int r = 0; r < board.getSize(); r++) {     
        for (int c = 0; c < board.getSize(); c++) { 
            if (!board.isValidMove(r, c)) {         
                continue;                          
            }

            Board next = board;                    
            next.makeMove(r, c, getSymbol());       
            int score = minimax(next, false);      
            
            if (score > bestScore) {              
                bestScore = score;                  
                row = r;                            
                col = c;                           
            }
        }
    }
}

int AIPlayer::evaluateBoard(const Board& board) const {
    char opponent = (getSymbol() == 'O') ? 'X' : 'O'; 
    if (board.checkWin(getSymbol())) {              
        return 10;
    }
    if (board.checkWin(opponent)) {                 
        return -10;
    }
    return 0;
}

int AIPlayer::minimax(const Board& board, bool isMaximizing) const {
    int score = evaluateBoard(board);               
    if (score != 0 || board.isFull()) {            
        return score;                               
    }

    char opponent = (getSymbol() == 'O') ? 'X' : 'O';
    char symbol = isMaximizing ? getSymbol() : opponent; 
    int bestScore = isMaximizing ? -1000 : 1000;   
    for (int r = 0; r < board.getSize(); r++) {     
        for (int c = 0; c < board.getSize(); c++) { 
            if (!board.isValidMove(r, c)) {         
                continue;                          
            }

            Board next = board;                    
            next.makeMove(r, c, symbol);            
            int result = minimax(next, !isMaximizing); 

            if (isMaximizing && result > bestScore) {  
                bestScore = result;
            }
            if (!isMaximizing && result < bestScore) { 
                bestScore = result;
            }
        }
    }

    return bestScore;                               

// --- END: MEMBER 5 (AI / Minimax) ---
