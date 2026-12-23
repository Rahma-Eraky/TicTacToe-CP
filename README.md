# Project 5 — Tic-Tac-Toe (X-O) Game (C++)

Autumn Training — Team 4. Implementation from scratch per SRS (no template code was provided).
5 classes (Board, Player, HumanPlayer, AIPlayer, Game) + enum Difficulty, single file `tictactoe.cpp`.

## Team
| Member | Group | Functions |
|---|---|---|
| Member 1 — NAME | Board Core | Board(), display, isValidMove, makeMove, getCell, getSize, reset |
| Member 2 — NAME | Win Check & Players | checkWin, isFull, Player(), getName, getSymbol, setName, ~Player, getMove = 0, HumanPlayer() |
| Member 3 — NAME | Human Input & Setup | HumanPlayer::getMove, Game(), ~Game, deleted copies, setupPvP, setupPvC, switchPlayer, reset |
| Member 4 — NAME | Game Flow | start, playRound, showMenu, handleHumanMove, handleAIMove, checkGameEnd, displayResult, main |
| Member 5 — NAME | AI / Minimax | enum Difficulty, AIPlayer(), getMove, setDifficulty, getRandomMove, getBestMove, evaluateBoard, minimax |

Each member writes only inside their `Member N Start / Member N End` section in `tictactoe.cpp`.

## How to run
g++ -std=c++11 -Wall -Wextra tictactoe.cpp -o ttt && ./ttt

Tests: g++ -std=c++11 -Wall -Wextra -DRUN_TESTS tictactoe.cpp -o ttt_test && ./ttt_test
