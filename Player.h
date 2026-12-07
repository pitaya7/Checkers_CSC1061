/*
 * Declaration for abstract Piece class its subclasses AIPlayer (computer opponent) and UserPlayer (player opponent)
 * The UserPlayer's chooseMove prompts the user to input a move, and checks it for legality.
 *
 * The AIPlayer's chooseMove and appraise methods choose a move by counting the each sides pieces to 
 *     get a "score" for how much advantage it's side has on the board, checking the resulting
 *      board of each possible move, recursively. 
 * The AIPlayer will tend to pick better moves if it has a high difficulty (set by user in main.cpp)
*/

#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include "Board.h"
#include "Piece.h"

// Constants for AIPlayer methods
const int MAN_VALUE = 10;
const int KING_VALUE = 15;
const int SCORE_MARGIN = 10;

static const Move QUIT_MOVE = Move{{-11,-11},{-11,-11}, {}};

class Player {
    protected:
        Color color_;
        int score;

    public:
        Player(Color color);
        
        virtual ~Player() = default;
        
        Color getColor() const;

        bool isRed() const;

        
        // Prompts UserPlayer for input, or starts AIPlayer's algorithm
        // only allows legal moves (gotten from board)
        // a return value equivalent to QUIT_MOVE (defined at top of this page) means
        // the user chooses to exit
        virtual Move chooseMove(const Board& board, const std::vector<Move>& legalMoves) = 0;


};


class UserPlayer : public Player {
    using Player::Player;
    public:
        Move chooseMove(const Board& board, const std::vector<Move>& legalMoves) override;
};



/* Non-user opponent. 
 * Lower difficulty (selected by user) chooses worse moves.
*/
class AIPlayer : public Player {
    using Player::Player;

    private:
        int difficulty_;
        int getBestScore(const Board&, int depth, Color turn) const;

    public:
        // constructor with difficulty
        AIPlayer(Color, int);

        // quantintative measure of how favourable the board is to the AI
        int appraise(const Board& board) const;

        Move chooseMove(const Board& board, const std::vector<Move>& legalMoves) override;
};












#endif