#include "Player.h"
#include "Piece.h"
#include <algorithm>
#include <vector>
#include <climits>
#include <iostream>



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


// promps user for keyboard input
Move UserPlayer::chooseMove(const Board& board, const std::vector<Move>& legalMoves) 
{
    while(true){
        if (isRed())
            cout << "Red";
        else
            cout << "Black";
        cout << "'s turn. Input 9 for help\n";
        
        int in1, in2, in3, in4;
        cin >> in1 >> in2 >> in3 >> in4;

        if (in1 == 9){
            cout << "Move format: fromRow fromCol toRow toCol. m to list moves, q to quit)\n";
            continue;
        }

        Location from{in1, in2};
        Location to{in3, in4};

        for (const Move& m : legalMoves) {
            if (m.start == from && m.end == to)
                return m;  // return legal move
        }
        cout << "Try again\n";
    }
};





//// AIPlayer ///


AIPlayer::AIPlayer(Color _color_, int difficulty): Player(_color_){
    this->difficulty_ = difficulty;    
}


/* Gives a "score" for the current board based on the number of pieces
* each team has (this team -> score+, other team -> score-), kings are weighted more
* Constant values might need changed if needed, they are at top of Player.h
*/
int AIPlayer::appraise(const Board& board) const {
    int score = 0;  // positive is good

    for (const Square& sq : board.getPieces()) {
        int value;
        if (sq.piece->isKing())
            value = KING_VALUE;
        else
            value = MAN_VALUE;

        if (sq.piece->getColor() == color_)
            score += value;  // own color
        else
            score -= value;  
    }
    return score;
}

Move AIPlayer::chooseMove(const Board& board, const std::vector<Move>& legalMoves) 
{
    // might pick a worse move sometimes, out of these
    std::vector<Move> bestMoves;
    
    // since the best move might still be bad (negative score)
    int bestScore = INT_MIN; 
    
    //int score = function that recursively checks moves; 
    for (const Move& m : legalMoves) {
        Board copy = board;
        copy.moveMove(m);

        // Try to maximize score after making this move
        int score = getBestScore(copy, difficulty_ - 1, (color_ == red) ? black : red);

        // TODO: erase if not within margin away from score
        if (score > (bestScore + SCORE_MARGIN)) {
            bestScore = score;
            bestMoves.clear();
            bestMoves.insert(bestMoves.begin(), m);
        }
        else if (score >= bestScore) {
            // tied with the best: add to the list
            bestMoves.push_back(m);
        }
    }

    // more likely to chose a bad move with low difficulty
    int self_sabotage = rand() % (4 - difficulty_);
    
    if (self_sabotage >= bestMoves.size())
        return bestMoves[0];

    return bestMoves[self_sabotage];
}


// Recursively make each move and apparaise the board each time
// the depth (parameter) depends on difficulty
// For each next move the score from the moves after that is compared 
// by calling itself with depth-1 and each new move, until depth=0

int AIPlayer::getBestScore(const Board& board, int depth, Color toMove) const 
{
    // base case
    if (depth == 0)
        return appraise(board);  

    
    vector<Move> moves = board.getMoves(toMove);
    int highscore;
    if (toMove == color_)
        highscore = INT_MIN;
    else 
        highscore = INT_MAX; // minimizing opp. score

    for (const Move& m : moves) {
        // make copy of the board but with this move done
        Board boardcopy = board;
        boardcopy.moveMove(m);

        int score = getBestScore(boardcopy, depth - 1, (color_ == red) ? black : red);

        if (toMove == color_ && score > highscore)
            highscore = score;

        // "highscore" = most negative, on the opponent's turn
        if (toMove != color_ && score < highscore)
            highscore = score;
    }

    return highscore;
};
