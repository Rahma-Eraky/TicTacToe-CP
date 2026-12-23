// Project 5 — Tic-Tac-Toe (X-O) Game (C++)
// Autumn Training — Team 4
// No template code was provided by the instructor; build from scratch per SRS.
// Single file: tictactoe.cpp | C++11 or higher
// Compile:      g++ -std=c++11 -Wall -Wextra tictactoe.cpp -o ttt
// Test compile: g++ -std=c++11 -Wall -Wextra -DRUN_TESTS tictactoe.cpp -o ttt_test
//
// Each member writes ONLY inside their Member Start / Member End section.

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// ============================ Member 5 Start ============================
// (enum only here — AIPlayer functions are in Member 5 section below)
enum Difficulty { EASY, HARD };
// ============================= Member 5 End =============================

// ------------------------- Class declarations -------------------------
// Shared skeleton from the SRS — do not change signatures.

class Board {
private:
    vector<vector<char>> grid;  // size x size, empty cell = ' '
    const int size;             // default 3, set once in constructor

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
    char symbol;  // 'X' or 'O', fixed for lifetime

public:
    Player(const string& name, char symbol);
    virtual ~Player() {}
    string getName() const;
    char getSymbol() const;
    void setName(const string& name);
    virtual void getMove(int& row, int& col) = 0;  // pure virtual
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
    Player* player1;        // owning pointer
    Player* player2;        // owning pointer
    Player* currentPlayer;  // non-owning (alias of player1/player2)
    Player* winner;         // non-owning, nullptr = no winner / draw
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

// ============================ Member 1 Start ============================
// Board Core (easiest): Board(), display(), isValidMove(), makeMove(),
// getCell(), getSize(), reset()

// TODO Member 1: initialize const size in member-initializer list,
// build size x size grid of ' '.
Board::Board(int size) : size(size) {
    grid.assign(size, vector<char>(size, ' '));
}

// TODO Member 1: print 1-based column/row numbers and borders.
// Header: 4 spaces, column numbers separated by 3 spaces.
// Row: row number, 3 spaces, cells separated by " | ".
// Between rows: 2 spaces then "---+---+---" (generalize to N x N).
void Board::display() const {
}

// TODO Member 1: bounds check first, then grid[row][col] == ' '.
bool Board::isValidMove(int /*row*/, int /*col*/) const {
    return false;
}

// TODO Member 1: reuse isValidMove; invalid -> return false, change nothing.
bool Board::makeMove(int /*row*/, int /*col*/, char /*symbol*/) {
    return false;
}

// TODO Member 1: out-of-range returns ' '.
char Board::getCell(int /*row*/, int /*col*/) const {
    return ' ';
}

int Board::getSize() const {
    return size;
}

// TODO Member 1: set every cell to ' ', keep size.
void Board::reset() {
}

// ============================= Member 1 End =============================

// ============================ Member 2 Start ============================
// Win Check & Players: checkWin(), isFull(), Player(), getName(),
// getSymbol(), setName(), HumanPlayer()

// TODO Member 2: any full row / column / main diagonal / anti-diagonal
// of symbol. checkWin(' ') must never be true.
bool Board::checkWin(char /*symbol*/) const {
    return false;
}

// TODO Member 2: true when no cell == ' '.
bool Board::isFull() const {
    return false;
}

// TODO Member 2: store name and symbol.
Player::Player(const string& /*name*/, char /*symbol*/) {
}

string Player::getName() const {
    return "";
}

char Player::getSymbol() const {
    return ' ';
}

// TODO Member 2: replace name (symbol never changes).
void Player::setName(const string& /*name*/) {
}

// TODO Member 2: forward name/symbol to Player constructor.
HumanPlayer::HumanPlayer(const string& name, char symbol)
    : Player(name, symbol) {
}

// ============================= Member 2 End =============================

// ============================ Member 3 Start ============================
// Human Input & Game Setup: HumanPlayer::getMove(), Game(), ~Game(),
// setupPvP(), setupPvC(), switchPlayer(), Game::reset()
// (Game deleted copy constructor/assignment are in the declaration above.)

// TODO Member 3: read one whole line (getline + istringstream), parse
// exactly two integers, subtract 1 from each (0-based). Not exactly two
// integers or EOF -> row = col = -1. Do not check occupancy.
void HumanPlayer::getMove(int& row, int& col) {
    row = col = -1;
}

// TODO Member 3: board 3x3 empty, player1/player2/currentPlayer/winner
// = nullptr, exitRequested = false, srand(time(nullptr)) exactly once.
Game::Game()
    : player1(nullptr), player2(nullptr), currentPlayer(nullptr),
      winner(nullptr), exitRequested(false) {
}

// TODO Member 3: delete player1 and player2 once each if non-null.
// Never delete currentPlayer/winner (aliases).
Game::~Game() {
}

// TODO Member 3: prompt Player 1 (X) and Player 2 (O) names, empty name
// defaults to "Player 1"/"Player 2", create two HumanPlayers with new.
void Game::setupPvP() {
}

// TODO Member 3: prompt human name (X), empty -> "Player 1";
// player1 = new HumanPlayer(name, 'X');
// player2 = new AIPlayer("Computer", 'O', difficulty);
void Game::setupPvC(Difficulty /*difficulty*/) {
}

// TODO Member 3: toggle currentPlayer between player1 and player2.
void Game::switchPlayer() {
}

// TODO Member 3: board.reset(), winner = nullptr,
// currentPlayer = player1, keep players.
void Game::reset() {
}

// ============================= Member 3 End =============================

// ============================ Member 4 Start ============================
// Game Flow: start(), playRound(), showMenu(), handleHumanMove(),
// handleAIMove(), checkGameEnd(), displayResult(), main()

// TODO Member 4: loop until exit: showMenu; if exitRequested print
// goodbye and return; else playRound, display final board,
// displayResult, ask replay (y/Y same players, n/N menu, else re-ask).
void Game::start() {
}

// TODO Member 4: reset board, currentPlayer = player1, repeat:
// display board -> get move -> place -> checkGameEnd -> switchPlayer
// until game ends. Handler: dynamic_cast<AIPlayer*>(currentPlayer)
// non-null -> handleAIMove, else handleHumanMove.
void Game::playRound() {
}

// TODO Member 4: exact menu (TIC-TAC-TOE GAME / ================ /
// 1 Player vs Player, 2 Player vs Computer (Easy),
// 3 Player vs Computer (Hard), 4 Exit, "Select game mode:").
// Invalid input -> invalid-choice message, re-prompt.
// Dispatch setupPvP / setupPvC(EASY) / setupPvC(HARD) / exitRequested.
// Delete/null old players before new setup.
void Game::showMenu() {
}

// TODO Member 4: loop until legal move placed. Turn prompt NAME (S),
// player->getMove(row, col); -1 or out of range -> invalid-input
// message (two numbers 1-3), re-ask; occupied -> already-taken
// message, re-ask; else board.makeMove and return.
// EOF -> exitRequested = true, end round cleanly.
void Game::handleHumanMove(Player* /*player*/) {
}

// TODO Member 4: getRandomMove/getBestMove by difficulty, place with
// makeMove, announce computer move with 1-based row/column.
void Game::handleAIMove(AIPlayer* /*aiPlayer*/) {
}

// TODO Member 4: call right after a move, before switchPlayer.
// Current player wins -> winner = currentPlayer, true.
// Else board full -> winner stays nullptr (draw), true. Else false.
bool Game::checkGameEnd() {
    return false;
}

// TODO Member 4: exact result messages from SRS section 6.10
// (human win / computer win / draw).
void Game::displayResult() const {
}

#ifndef RUN_TESTS
int main() {
    Game game;
    game.start();
    return 0;
}
#else
int main() {
    // TODO Member 4: Section 9 tests (14 tests) go here.
    return 0;
}
#endif

// ============================= Member 4 End =============================

// ============================ Member 5 Start ============================
// AI (hardest): enum Difficulty (top of file), AIPlayer(), getMove(),
// setDifficulty(), getRandomMove(), getBestMove(), evaluateBoard(),
// minimax()

// TODO Member 5: forward name/symbol to Player, store difficulty.
AIPlayer::AIPlayer(const string& name, char symbol, Difficulty difficulty)
    : Player(name, symbol), difficulty(difficulty) {
}

// TODO Member 5: dispatch by difficulty (Game calls helpers directly
// through handleAIMove because base getMove has no Board parameter).
void AIPlayer::getMove(int& row, int& col) {
    row = col = -1;
}

void AIPlayer::setDifficulty(Difficulty newDifficulty) {
    difficulty = newDifficulty;
}

// TODO Member 5: collect empty cells, choose uniformly rand() % count;
// none -> row = col = -1.
void AIPlayer::getRandomMove(const Board& /*board*/, int& row, int& col) const {
    row = col = -1;
}

// TODO Member 5: bestScore = -1000, row = col = -1, scan row-major;
// copy board, place AI symbol, minimax(copy, false);
// update only if score > bestScore (first best wins ties).
// Original board unchanged.
void AIPlayer::getBestMove(Board& /*board*/, int& row, int& col) const {
    row = col = -1;
}

// TODO Member 5: +10 AI symbol wins, -10 opponent wins, else 0.
int AIPlayer::evaluateBoard(const Board& /*board*/) const {
    return 0;
}

// TODO Member 5: base case evaluateBoard (+10/-10 or full -> return).
// Maximizing: AI symbol on copies, max of minimax(copy, false).
// Minimizing: opponent symbol on copies, min of minimax(copy, true).
// No depth bonus.
int AIPlayer::minimax(const Board& /*board*/, bool /*isMaximizing*/) const {
    return 0;
}

// ============================= Member 5 End =============================
