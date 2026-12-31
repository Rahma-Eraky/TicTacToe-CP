#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

enum Difficulty { EASY, HARD };

// --- START: MEMBER 1 (Board Core) ---
class Board {
private:
    const int size;
    vector<vector<char>> grid;

public:
    Board(int size = 3)
        : size(size), grid(size, vector<char>(size, ' ')) {
    }

    void display() const {

        // Print column numbers
        cout << "    ";

        for (int col = 0; col < size; col++) {
            cout << col + 1;

            if (col < size - 1) {
                cout << "   ";
            }
        }

        cout << endl;

        // Print rows and their cells
        for (int row = 0; row < size; row++) {
            cout << row + 1 << "   ";

            for (int col = 0; col < size; col++) {

                cout << grid[row][col];
                if (col < size - 1) {
                    cout << " | ";
                }
            }
            cout << endl;

            // Print separator between rows
            if (row < size - 1) {
                cout << "   ";

                for (int col = 0; col < size; col++) {
                    cout << "---";
                    if (col < size - 1) {
                        cout << "+";
                    }
                }
                cout << endl;
            }
        }
    }

    bool isValidMove(int row, int col) const {

        // Check boundaries
        if (row < 0 || row >= size ||
            col < 0 || col >= size) {
            return false;
        }
        // Check if the cell is empty
        return grid[row][col] == ' ';
    }

    // Place a player's symbol on the board
    bool makeMove(int row, int col, char symbol) {

        if (!isValidMove(row, col)) {
            return false;
        }
        grid[row][col] = symbol;
        return true;
    }

    char getCell(int row, int col) const {

        if (row < 0 || row >= size ||
            col < 0 || col >= size) {
            return ' ';
        }
        return grid[row][col];
    }

    int getSize() const {
        return size;
    }

    void reset() {

        for (int row = 0; row < size; row++) {

            for (int col = 0; col < size; col++) {
                grid[row][col] = ' ';
            }
        }
    }

    // Check if a player has won
    bool checkWin(char symbol) const {
    if (symbol == ' ') {
        return false;
    }

    // Check rows
    for (int row = 0; row < size; row++) {

        bool win = true;

        for (int col = 0; col < size; col++) {

            if (grid[row][col] != symbol) {
                win = false;
                break;
            }
        }

        if (win) {
            return true;
        }
    }

    // Check columns
    for (int col = 0; col < size; col++) {

        bool win = true;

        for (int row = 0; row < size; row++) {

            if (grid[row][col] != symbol) {
                win = false;
                break;
            }
        }

        if (win) {
            return true;
        }
    }

    // Check main diagonal
    bool mainDiagonal = true;
    for (int i = 0; i < size; i++) {

        if (grid[i][i] != symbol) {
            mainDiagonal = false;
            break;
        }
    }
    if (mainDiagonal) {
        return true;
    }

    // Check anti-diagonal
    bool antiDiagonal = true;
    for (int i = 0; i < size; i++) {

        if (grid[i][size - 1 - i] != symbol) {
            antiDiagonal = false;
            break;
        }
    }
    if (antiDiagonal) {
        return true;
    }

    return false;
    }


    bool isFull() const {

    for (int row = 0; row < size; row++) {

        for (int col = 0; col < size; col++) {

            if (grid[row][col] == ' ') {
                return false;
            }
        }
    }

    return true;
    }
};

// --- END: MEMBER 1 (Board Core) ---
// --- START: MEMBER 2 (Win Check & Players) ---
class Player {
private:
    string name;
    char symbol;

public:
    Player(const string& name, char symbol){
        this->name = name;
        this->symbol = symbol;
    }
    virtual ~Player(){    
    }
    string getName() const{
        return name;
    }
    char getSymbol() const{
        return symbol;
    }
    void setName(const string& name){
        this->name = name;
    }
    virtual void getMove(int& row, int& col) = 0;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(const string& name, char symbol) 
    : Player(name, symbol){    
    }
    void getMove(int& row, int& col) override{
        string line;
        getline(cin, line);

        istringstream input(line);

        int r,c;
        string extra;
        if(!(input >> r >> c) || (input >> extra)){
            row = -1;
            col = -1;
            return;
        }
        row = r - 1;
        col = c - 1;
    }
};

// --- END: MEMBER 2 (Win Check & Players) ---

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

// --- START: MEMBER 3 (Human Input & Setup) ---

Game::Game()
    : board(),
      player1(nullptr),
      player2(nullptr),
      currentPlayer(nullptr),
      winner(nullptr),
      exitRequested(false) {
    srand(static_cast<unsigned int>(time(nullptr)));
}

Game::~Game() {
    if (player1 != nullptr) {
        delete player1;
        player1 = nullptr;
    }
    if (player2 != nullptr) {
        delete player2;
        player2 = nullptr;
    }
}

void Game::setupPvP() {
    string name1;
    string name2;

    cout << "Enter name for Player 1 (X): ";
    getline(cin, name1);
    if (name1.empty()) {
        name1 = "Player 1";
    }

    cout << "Enter name for Player 2 (O): ";
    getline(cin, name2);
    if (name2.empty()) {
        name2 = "Player 2";
    }

    player1 = new HumanPlayer(name1, 'X');
    player2 = new HumanPlayer(name2, 'O');
}

void Game::setupPvC(Difficulty difficulty) {
    string name;

    cout << "Enter your name (X): ";
    getline(cin, name);
    if (name.empty()) {
        name = "Player 1";
    }

    player1 = new HumanPlayer(name, 'X');
    player2 = new AIPlayer("Computer", 'O', difficulty);
}

void Game::switchPlayer() {
    currentPlayer = (currentPlayer == player1) ? player2 : player1;
}

void Game::reset() {
    board.reset();
    winner = nullptr;
    currentPlayer = player1;
}


// --- END: MEMBER 3 (Human Input & Setup) ---

// --- START: MEMBER 4 (Game Flow) ---

static Difficulty gameDifficulty = EASY;

void Game::start() {
    while (true) {
        showMenu();
        if (exitRequested) {
            cout << "Thank you for playing. Goodbye!" << endl;
            return;
        }
        bool playAgain = true;
        while (playAgain) {
            playRound();
            if (exitRequested) {
                cout << endl << "Thank you for playing. Goodbye!" << endl;
                return;
            }
            board.display();
            displayResult();
            while (true) {
                cout << "Play again with the same players? (y/n): ";
                string line;
                if (!getline(cin, line)) {
                    cout << endl << "Thank you for playing. Goodbye!" << endl;
                    exitRequested = true;
                    return;
                }
                istringstream in(line);
                string answer;
                string extra;
                in >> answer;
                bool single = !(in >> extra);
                if (single && (answer == "y" || answer == "Y")) {
                    break;
                }
                if (single && (answer == "n" || answer == "N")) {
                    playAgain = false;
                    break;
                }
                cout << "Invalid choice. Please enter y or n." << endl;
            }
        }
    }
}

void Game::playRound() {
    reset();
    while (true) {
        board.display();
        AIPlayer* aiPlayer = dynamic_cast<AIPlayer*>(currentPlayer);
        if (aiPlayer != nullptr) {
            handleAIMove(aiPlayer);
        } else {
            handleHumanMove(currentPlayer);
        }
        if (exitRequested) {
            return;
        }
        if (checkGameEnd()) {
            return;
        }
        switchPlayer();
    }
}

void Game::showMenu() {
    cout << endl;
    cout << "TIC-TAC-TOE GAME" << endl;
    cout << "================" << endl;
    cout << "1. Player vs Player" << endl;
    cout << "2. Player vs Computer (Easy)" << endl;
    cout << "3. Player vs Computer (Hard)" << endl;
    cout << "4. Exit" << endl;
    while (true) {
        cout << "Select game mode: ";
        string line;
        if (!getline(cin, line)) {
            cout << endl;
            exitRequested = true;
            return;
        }
        istringstream in(line);
        int choice = 0;
        string extra;
        if (!(in >> choice) || (in >> extra) || choice < 1 || choice > 4) {
            cout << "Invalid choice. Please enter a number from 1 to 4." << endl;
            continue;
        }
        if (choice == 4) {
            exitRequested = true;
            return;
        }
        delete player1;
        delete player2;
        player1 = nullptr;
        player2 = nullptr;
        currentPlayer = nullptr;
        winner = nullptr;
        if (choice == 1) {
            setupPvP();
        } else if (choice == 2) {
            gameDifficulty = EASY;
            setupPvC(EASY);
        } else {
            gameDifficulty = HARD;
            setupPvC(HARD);
        }
        currentPlayer = player1;
        return;
    }
}

void Game::handleHumanMove(Player* player) {
    int size = board.getSize();
    while (true) {
        cout << player->getName() << " (" << player->getSymbol()
             << "), enter your move (row column): ";
        int row = -1;
        int col = -1;
        player->getMove(row, col);
        if (row < 0 || row >= size || col < 0 || col >= size) {
            if (cin.eof()) {
                exitRequested = true;
                return;
            }
            cout << "Invalid input. Please enter two numbers from 1 to " << size << "." << endl;
            continue;
        }
        if (!board.isValidMove(row, col)) {
            cout << "That cell is already taken. Please choose another one." << endl;
            continue;
        }
        board.makeMove(row, col, player->getSymbol());
        return;
    }
}

void Game::handleAIMove(AIPlayer* aiPlayer) {
    int row = -1;
    int col = -1;
    if (gameDifficulty == HARD) {
        aiPlayer->getBestMove(board, row, col);
    } else {
        aiPlayer->getRandomMove(board, row, col);
    }
    if (board.makeMove(row, col, aiPlayer->getSymbol())) {
        cout << aiPlayer->getName() << " (" << aiPlayer->getSymbol() << ") played row "
             << row + 1 << ", column " << col + 1 << "." << endl;
    }
}

bool Game::checkGameEnd() {
    if (board.checkWin(currentPlayer->getSymbol())) {
        winner = currentPlayer;
        return true;
    }
    if (board.isFull()) {
        winner = nullptr;
        return true;
    }
    return false;
}

void Game::displayResult() const {
    if (winner == nullptr) {
        cout << "It's a draw!" << endl;
    } else if (dynamic_cast<AIPlayer*>(winner) != nullptr) {
        cout << "The computer wins! Better luck next time." << endl;
    } else {
        cout << "Congratulations " << winner->getName() << " (" << winner->getSymbol()
             << "), you win!" << endl;
    }
}

int main() {
    Game game;
    game.start();
    return 0;
}

// --- END: MEMBER 4 (Game Flow) ---

// --- START: MEMBER 5 (AI / Minimax) ---
AIPlayer::AIPlayer(const string& name, char symbol, Difficulty difficulty)
    : Player(name, symbol), difficulty(difficulty) {
}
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

}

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

}

// --- END: MEMBER 5 (AI / Minimax) ---
