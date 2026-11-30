#include "Player.h"
#include "Piece.h"
#include <algorithm>
#include <climits>


// TODO

using namespace std;


// common Player methods

Player::Player(Color color) {
    color_ = color;
}

Color Player::getColor() const { 
    return color_; 
}

bool Player::isRed() const {
    return color_ == red;
}



//// UserPlayer ///

Move UserPlayer::chooseMove(const Board& board, const std::vector<Move>& legalMoves) 
{
// TODO
    return Move();
};



//// AIPlayer ///



Move AIPlayer::chooseMove(const Board& board, const std::vector<Move>& legalMoves) 
{

    // might pick a worse move sometimes, out of these
    std::vector<Move> goodMoves;
    
    // since the best move might still be bad (negative score)
    int maxScore = INT_MIN; 
    
    // TODO!
    //int score = function that recursively checks moves; 


    return Move();
}