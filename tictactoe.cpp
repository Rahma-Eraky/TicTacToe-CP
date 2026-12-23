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

// --- END: MEMBER 5 (AI / Minimax) ---
