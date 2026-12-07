/*  
* Declaration of Board class and Move struct.
* Move has a beginning and end location, and any piece(s) captured during it.
* 
* Board has a BoardHashMap which the pieces are stored in.
* Board also has methods related to moving pieces, and displays the board.
*
*
Initial Checkers board:
*
*    0 1 2 3 4 5 6 7 
*  +-----------------+
* 7|   r   r   r   r |
* 6| r   r   r   r   | 
* 5|   r   r   r   r |
* 4|                 |     b = black men
* 3|                 |     r = red men
* 2| b   b   b   b   |     B = black king (not shown)
* 1|   b   b   b   b |     R = red king (not shown)
* 0| b   b   b   b   |     
*  +-----------------+
*
* Bottom left is (0,0)
*
*
*/

#ifndef BOARD_H
#define BOARD_H


#include <vector>
#include "Piece.h"
#include "Location.h"
#include "BoardHashMap.h"

// height and witdth (number of squares) of board
static const int BOARD_SIZE = 8;


struct Move
{
    // for moves with multiple jumps, collect capturable pieces to remove at once
    Location start;
    Location end;
    std::vector<Location> captured;
};


class Board 
{            
private:
    BoardHashMap pieces; 
    
    // called by Board's own movePiece()
    void maybePromote(const Location&);


public:
    Board();
    ~Board() = default;

    
    void displayBoard(Color side) const;
    
    // all moves for all [color] pieces
    std::vector<Move> getMoves(Color) const; 
    

    bool movePiece(Location, Location destination);  
    void moveMove(const Move&); 
    
    std::vector<Square> getPieces() const;
    
    // nullptr if the location doesn't have a piece
    Piece* getPiece(const Location&) const;

    //bool capturePiece(const Location&);


    bool removePiece(const Location& loc);

    int pieceCount() const;
    


};






















#endif

