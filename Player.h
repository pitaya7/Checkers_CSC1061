

#ifndef PLAYER_H
#define PLAYER_H


#include <string>
#include <vector>
#include "Board.h"
#include "Piece.h"


const int MAN_VALUE = 10;
const int KING_VALUE = 15;
const int SCORE_MARGIN = 100;

class Player {
    protected:
        Color color_;
        int score;

    public:
        Player(Color color);
        
        virtual ~Player() = default;
        
        Color getColor() const;

        bool isRed() const;

        
        int getScore;
        
        // Prompts UserPlayer for input, or starts AIPlayer's algorithm
        // only allows legal moves (gotten from board)
        virtual Move chooseMove(const Board& board, const std::vector<Move>& legalMoves) = 0;


};


class UserPlayer : public Player {
    using Player::Player;
    public:
        Move chooseMove(const Board& board, const std::vector<Move>& legalMoves) override;
};



/* Non-user opponent. 
 * Lower difficulty (selected by user) chooses worse moves.
 * TODO: implement choosemove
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