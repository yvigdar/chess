#include "Bishop.h"

std::vector<std::string> Bishop::getAvailableMoves(const Board* board, Coord location) const
{
    std::vector<std::string> availableMoves;

    // a vector containing all the pairs
    std::vector<std::pair<int, int>> diagonals = {
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    // check all the available moves in each direction
    for (const std::pair<int, int>& dir : diagonals)
    {
        getDirection(board, location, availableMoves, dir.first, dir.second);
    }

    return availableMoves;
}
