
#include "Board.h"
#include "BoardHashMap.h"
#include "Location.h"

#include "Piece.h"
#include <memory>
#include <iostream>
#include <ncurses.h>
#include <vector>

using namespace std;




Board::Board() 
{
    // initialize board with all pieces
    // 3 rows for each side ( 4 pieces each row)
    // alternating columns (8 total cols)
    for (int r = 0; r < BOARD_SIZE; r++) 
    {
        
    //TODO: test

        Color color;

        if (r < 3) { // first 3 rows
            color = black;
        }
        else if (r >= 5){ // rows 5-7
            color = red;
        }
        else {
            continue; // ignore middle rows (no pieces)
        }

        int c; // column
        if (r % 2 == 0){
            // rows 0, 2, 6 have pieces at col 0
            c = 0; 
        }
        else {
            c = 1; // other rows are offset by 1
        }

        while (c < BOARD_SIZE) {
            Location loc{r, c};
            pieces.put(loc, new Man(color, loc));

            c += 2;  // piece every other col
        }

    }
};


Piece* Board::getPiece(const Location& square) const {
    return pieces.get(square);
};


vector<Square> Board::getPieces() const {
    return pieces.getAll();
};


int Board::pieceCount() const { 
    return pieces.size(); 
}



vector<Move> Board::getMoves(Color color) const {
    vector<Move> moves;
    for (const Square& sq : pieces.getAll()){


    }
    // TODO: forced captures

    return moves;
}



// checks if locations are valid and square is unoccupied
bool Board::movePiece(Location current, Location destination) {
    if (!pieces.contains(current))
        return false;   // nothing to move
    if (!BoardHashMap::isValid(destination) || pieces.contains(destination))
        return false;   // off-board, light square, or occupied

    /* 1) take the piece off the board and copy
     * 2) move piece 
     * 3) put on board at new location
     * 4) check promotion
    */
    Piece* p = pieces.remove(current); 
    p->moveTo(destination); 
    pieces.put(destination, p); 
    maybePromote(destination);

    return true;
};

// takes a Move (which should only be created for valid moves)
void Board::moveMove(const Move& move) {
    for (const auto& sq : move.captured)
        removePiece(sq);
};

bool Board::removePiece(const Location& loc){
    return pieces.erase(loc);
};


//bool Board::capturePiece(const Location& loc){
//};

// promote if piece is on far side of board, otherwise do nothing
// black needs to be on row 7 (= BOARD_SIZE - 1) and red on 0
void Board::maybePromote(const Location& loc){
    Piece* p = pieces.get(loc);
    if (!p || p->getSymbol() == 'R' || p->getSymbol() == 'B')
        return;   // p is nullptr (empty loc) or is a King

    Color c = p->getColor();
    int lastRow = (c == black) ? BOARD_SIZE - 1 : 0;
    if (loc.row == lastRow){
        pieces.erase(loc);                    // delete the Man
        pieces.put(loc, new King(c, loc));    // replace w/ a King  
    }  
};

// print board to console
void Board::displayBoard(Color side) const {
// TODO: flipped view depending on side 

    cout << "   ";
    for (int i = 0; i < BOARD_SIZE; i++){
        cout << i << " ";
    }
    
    cout << "\n  +-";
    for (int c = 0; c < BOARD_SIZE; c++){
        cout << "--";        
    }
    cout << "+\n";

    for (int r = 0; r < BOARD_SIZE; r++){
        cout << ' ' << r << "| ";
        for (int c = 0; c < BOARD_SIZE; c++){
            //Location loc{r, c};
            Piece* p = Board::getPiece(Location{r,c});
            if (p){
                cout << p->getSymbol(); 
            }
            else {
                cout << " ";
            }
            cout << " ";
        }    
        cout << "|" << endl;    
    }

    cout << "  +-";
    for (int c = 0; c < BOARD_SIZE; c++){
        cout << "--";        
    }
    cout << "+\n\n";




}
