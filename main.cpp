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
#include "Player.h"
#include "Piece.h"
#include "Location.h"
#include <ncurses.h>
#include <form.h>
#include <ostream>

using namespace std;


int main()
{
 
    Board board;
    Location loc{.row=4,.column=5};
    cout << loc.column <<endl;
    board.displayBoard(red);
    
    board.movePiece({2, 0}, {3, 1});   // black steps forward
    board.displayBoard(black);


    /* initscr();
    //TODO 
    
    // display menu, prompt

    // init board, players, pieces

    // loop: play current player's turn, currentturn++
    // end if game won or stalemate (or user input is "quit")
    endwin(); */

};
