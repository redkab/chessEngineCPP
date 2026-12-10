#pragma once
#include<utility>
#include<vector>
#include "moves.hpp"
class Board
{
    private:
        char b[8][8];

    public:
        Board();

        void reset();
        void print();
        bool isInside(int row, int col);
        bool isEmpty(int row, int col);
        char getPiece(int row, int col);
        void setPiece(int row, int col, char piece);
        int sgn(int x);
        bool isTeam(std::pair<int, int>a, std::pair<int, int>b);
        bool isValidKnightMove(Move m);
        bool isBlack(std::pair<int, int>s);
        bool isWhite(std::pair<int, int>s);
        bool isValidBishopMove(Move m);
        bool isValidRookMove(Move m);
        bool isValidQueenMove(Move m);
        bool isValidKingMove(Move m);

        bool turn;
        std::vector<bool> wpMove2,bpMove2;
        bool wKingMoved,bKingMoved;
        bool wRookLMoved,wRookRMoved;
        bool bRookLMoved,bRookRMoved;


        bool isValidPawnMove(Move m);
        bool isInCheck(bool colour);
        bool isLegal(Move m);
        bool isBlack(char c);
        bool isWhite(char c);
        bool isTeam(char a,char b);

        void makeMove(Move m);

        bool isCheckMate();
        bool isStaleMate();

        std::vector<Move> generateLegalMoves();
};
