#include "Queen.h"

std::vector<std::string> Queen::getAvailableMoves(const Board* board, Coord location) const
{
    std::vector<std::string> availableMoves;

    // a vector containing all the pairs
    std::vector<std::pair<int, int>> directions = {
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1},  // diagonals
        {1, 0}, {0, 1}, {-1, 0}, {0, -1}    // straight lines
    };

    // check all the available moves in each direction
    for (const std::pair<int, int>& dir : directions)
    {
        getDirection(board, location, availableMoves, dir.first, dir.second);
    }

	return availableMoves;
}
