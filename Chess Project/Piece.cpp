#include "Piece.h"

std::vector<std::string> Piece::getAttackedSquares(const Board* board, Coord location) const
{
    // return the other function unless its a pawn and then we change this
    return getAvailableMoves(board, location);
}

bool Piece::getColor() const
{
    return color;
}

string Piece::getType() const
{
    return type;
}

