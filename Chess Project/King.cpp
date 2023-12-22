#include "King.h"

std::vector<std::string> King::getAvailableMoves(const Board* board, Coord location) const
{
	std::vector<std::string> availableMoves;

	// all the directions the king can move it
	std::vector<std::pair<int, int>> directions = {
		{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}
	};


	// loop through all the directions
	for (const std::pair<int, int>& dir : directions)
	{
		// get the new coord
		Coord newCoord = Coord(location.x + dir.first, location.y + dir.second);
		
		// if the square is in the screen limits and is empty or has an enemy piece on it you will be able to get it
		if (Board::inBoundries(newCoord) && (board->isEmpty(newCoord) || board->getPieceUsingCoord(newCoord)->getColor() != color))
		{
			availableMoves.push_back(Board::coordToString(newCoord));
		}
	}
	
	return availableMoves;
}
