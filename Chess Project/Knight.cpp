#include "Knight.h"

std::vector<std::string> Knight::getAvailableMoves(const Board* board, Coord location) const
{
	std::vector<std::string> availableMoves;
	Coord current;

	// all the possible jumps the knight can make
	std::vector<std::pair<int, int>> jumps = {
		{2, -1}, {2, 1}, {-1, -2}, {1, -2},
		{-2, -1}, {-2, 1}, {-1, 2}, {1, 2}
	};

	for (const std::pair<int, int>& dir : jumps) // loop through them
	{
		current = Coord(location.x + dir.first, location.y + dir.second);
		// check if the square that the knight lands on is legal
		if (checkSquare(board, current)) 
		{
			availableMoves.push_back(Board::coordToString(current)); // push back the possible move
		}
	}

	return availableMoves;
}

bool Knight::checkSquare(const Board* board, Coord location) const
{
	// first it will check if the location is off of the map
	if (!Board::inBoundries(location))
	{
		return false;
	}


	Piece* currentPiece = board->getPieceUsingCoord(location);
	// if the target square is empty return true
	if (!currentPiece)
	{
		return true;
	}

	// checks if there is a piece in the square and if its a different color
	if (currentPiece->getColor() != color)
	{
		return true;
	}
	
	return false;
}

