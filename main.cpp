/*
 * 
 * 
 * 
 * 
 * 
 * 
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
        
        if (typeid(currentPlayer) == typeid(AIPlayer)) // no need to print for AI
            board.displayBoard(currentPlayer->getColor());

        // check if game is over
        vector<Move> legalMoves = board.getMoves(currentPlayer->getColor());
        if (legalMoves.empty()) {
            if (currentPlayer->isRed())
                cout << "\nRed wins\n";
            else {
                cout << "\nBlack wins!\n";
            }
            return;
        }

        // otherwise play turn
        Move move = currentPlayer->chooseMove(board, legalMoves);
        
        board.moveMove(move);
        cout << (currentPlayer->isRed() ? "Red" : "Black") << " moved from "
             << move.start.row << ' ' << move.start.column << " to "
             << move.end.row << ' ' << move.end.column << endl;
        
        currentTurn++;
    }

};


int main()
{
    cout << "\n *** Welcome to checkers *** \n";
    while (true)
    {
        cout << "\n options:\n 1: PvP\n 2: PvC\n q: quit\n";
        
        string input;
        cin >> input;
        if (input == "q" || !cin)
            break;

        UserPlayer P1(black);
        if (input == "1") {
            UserPlayer P2(red);
            playGame(P1, P2);
        }
        else if (input == "2"){
            cout << "Choose Difficulty.\n 1: Easy\n  2: Medium\n  3: Hard\n  q: go back\n";
            string in; 
            int diff;
            cin >> in;  
            if (in != "q"){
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
            }
            cout << "ok\n";
            continue;
        }

        break;

    }
    return 0;
};