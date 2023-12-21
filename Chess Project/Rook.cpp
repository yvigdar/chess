#include "Rook.h"

std::vector<std::string> Rook::getAvailableMoves(const Board* board, Coord location) const
{
    std::vector<std::string> availableMoves;

    // a vector containing all the pairs of straight lines that we need to check
    std::vector<std::pair<int, int>> straight = {
        {1, 0}, {0, 1}, {-1, 0}, {0, -1}
    };

    // check all the available moves in each direction
    for (const std::pair<int, int>& dir : straight)
    {
        getDirection(board, location, availableMoves, dir.first, dir.second);
    }

    return availableMoves;
}