/*
 * Checkers capstone project
 * 
 * Natalie Summers
 * CSC 1061 
 * December 2026
 * 
 * Required concepts included:
 *
 * Abstract classes: 
 *      - Piece class, Player class
 * Inheritance:
 *      - Piece->Man/King
 *      - Player->UserPlayer/AIPlayer
 * Polymorphism:
 *      - Abstract class methods, e.g. Player's chooseMove method
 * Recursion:
 *      - AIPlayer's getBestScore method 
 * Overloaded operators: 
 *      - Location: ==, +, *
 *      - BoardHashMap: =
 * ADT implementation:
 *      - Map/Hash table: BoardHashMap.h
 * 
*/

#include <iostream>
#include "Board.h"
#include <form.h>
#include <ostream>

#include "Player.h"
#include "Piece.h"
#include "Location.h"
#include "Board.h"


using namespace std;


// players: P1: black, P2: red
static void playGame(Player& blackPlayer, Player& redPlayer)
{
    Board board;
    int currentTurn = 0; 

    while (true) {

        Player* currentPlayer;
        // decide current turn
        if (currentTurn % 2 == 0)
            currentPlayer = &blackPlayer;
        else {
            currentPlayer = &redPlayer;
        }
        
        if (typeid(*currentPlayer) == typeid(UserPlayer)){ // no need to print for AI
            board.displayBoard(currentPlayer->getColor());
        }
        

        // check if game is over (current player loses)
        vector<Move> legalMoves = board.getMoves(currentPlayer->getColor());
        if (legalMoves.empty()) {
            if (currentPlayer->isRed()) 
                cout << "\nBlack wins\n"; 
            else {
                cout << "\nRed wins!\n";
            }
            return;
        }

        if (currentTurn < 1)
            cout << "Move format: fromRow [enter] fromCol [enter] toRow [enter] toCol [enter]. m to list moves, q to quit)\n";

        // otherwise play turn
        Move move = currentPlayer->chooseMove(board, legalMoves);
        
        // if chooseMove returns QUIT_MOVE, quit game
        if (move.start == QUIT_MOVE.start) { 
            cout << "quitting\n";
            return;
        }

        board.moveMove(move);
        cout << (currentPlayer->isRed() ? "Red" : "Black") << " moved from ("
             << move.start.row << ", " << move.start.column << ") to ("
             << move.end.row << ", " << move.end.column << ")\n";
        
        currentTurn++;
    }

};


int main()
{
    while (true)
    {
        cout << "\n *** Welcome to checkers ***";
        cout << "\n Options:\n  1: PvP\n  2: PvC\n  q: quit\n";
        
        string input;
        cin >> input;
        if (input == "q" || !cin){
            cout << "ok\n\n";
            break;
        }

        UserPlayer P1(black);
        if (input == "1") {
            UserPlayer P2(red);
            playGame(P1, P2);
        }
        else if (input == "2"){
            cout << "Choose Difficulty.\n  1: Easy\n  2: Medium\n  3: Hard\n  q: go back\n ";
            string in; 
            int diff;
            cin >> in;  
            if (in == "q"){
                continue;
            }
            if (in == "1") 
                diff = 1;
            else if (in == "2") 
                diff = 2;
            else if (in == "3") 
                diff = 3;
            else {
                cout << "Invalid\n";
                continue;
            }
            AIPlayer P2(red, diff);
            playGame(P1, P2);
            cout << "ok\n";
            continue;
        }

        break;

    }
    return 0;
};