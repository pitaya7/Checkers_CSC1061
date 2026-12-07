
#include "Board.h"
#include "BoardHashMap.h"
#include "Location.h"

#include "Piece.h"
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

        // rows 0, 2, 6 have pieces at col 0, odd rows offset by 1
        int c = (r % 2 == 0) ? 0 : 1;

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


vector<Move> Board::getMoves(Color color) const 
{
    vector<Move> jumps; // forced captures
    vector<Move> moves; // normal moves (by 1 diagonal)

    for (const Square& sq : pieces.getAll()) {
        if (sq.piece->getColor() != color) { 
            continue; 
        }

        //vector<Location> captured;  // only jumps

        // put result into jumps and captured
        //findJumps(sq.piece, sq.location, sq.location, captured);


        for (const Location& offset : sq.piece->getOffsets()) {

            Location next_sq = sq.location + offset;
            Location next_next_sq = sq.location + offset * 2; // where a jump would go

            //normal moves
            if (BoardHashMap::isValid(next_sq) && getPiece(next_sq) == nullptr) {
                moves.push_back(Move{sq.location, next_sq, {}});
            }

            // jump
            Piece* other = getPiece(next_sq);
            if (other != nullptr && other->getColor() != color &&
                BoardHashMap::isValid(next_next_sq) && getPiece(next_next_sq) == nullptr) {
                moves.push_back(Move{sq.location, next_next_sq, {next_sq}});
            }
        }
    }

    if (!jumps.empty())
        return jumps; 
    return moves;
};



// checks if locations are valid and square is unoccupied
bool Board::movePiece(Location current, Location destination) 
{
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
void Board::moveMove(const Move& move) 
{
    for (const auto& sq : move.captured)
        removePiece(sq);

    movePiece(move.start, move.end);
};

bool Board::removePiece(const Location& loc) {
    Piece* rmv_piece = pieces.remove(loc);
    if (!rmv_piece)
        return false; // not found/invalid

    delete rmv_piece;
    return true;
};

// promote if piece is on far side of board, otherwise do nothing
// black needs to be on row 7 (= BOARD_SIZE - 1) and red on 0
void Board::maybePromote(const Location& loc) {
    Piece* p = pieces.get(loc);
    if (!p || p->isKing())
        return;   // p is nullptr (empty loc) or is a King

    Color c = p->getColor();
    int lastRow = (c == black) ? BOARD_SIZE - 1 : 0;
    if (loc.row == lastRow){
        Piece* man = pieces.remove(loc);   // delete the Man
        delete man;
        pieces.put(loc, new King(c, loc));    // replace w/ a King  
    }  
};


// print board to console
void Board::displayBoard(Color side) const 
{
    bool sideBlack = (side == Color::black);

    cout << "\n    ";
    for (int i = 0; i < BOARD_SIZE; i++){
        cout << i << " ";
    }
    
    cout << "\n  +-";
    for (int c = 0; c < BOARD_SIZE; c++){
        cout << "--";        
    }
    cout << "+\n";

    for (int i = 0; i < BOARD_SIZE; i++){
        int row = sideBlack ? BOARD_SIZE - 1 - i : i; 
        cout << ' ' << row << "| ";
        for (int c = 0; c < BOARD_SIZE; c++){
            int col = c; //sideBlack ? i : (BOARD_SIZE - 1 - i);

            Location loc{row, col};
            Piece* p = Board::getPiece(loc);
            if (p){
                cout << p->getSymbol(); 
            }
            else {  // '.' for valid dark squares
                cout << (BoardHashMap::isValid(loc) ? '.' : ' ');
            }
            cout << ' ';
        }    
        cout << "|\n";    
    }

    cout << "  +-";
    for (int c = 0; c < BOARD_SIZE; c++){
        cout << "--";        
    }
    cout << "+\n\n";




};
