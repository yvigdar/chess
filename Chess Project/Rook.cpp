#include "Rook.h"

std::vector<std::string> Rook::getAvailableMoves(const Board* board, Coord location) const
{
	std::vector<std::string> availableMoves;

	// check all the available moves in all the directions
	getLine(board, location, availableMoves, 1, 0);
	getLine(board, location, availableMoves, 0, 1);
	getLine(board, location, availableMoves, -1, 0);
	getLine(board, location, availableMoves, 0, -1);

	return availableMoves;
}

void Rook::getLine(const Board* board, Coord location, std::vector<std::string>& availableMoves, int x, int y) const
{
	Piece* current = nullptr;
	// offset the location
	location.x += x;
	location.y += y;
	// loop while the diagonal is still in range
	while (x < CHESSBOARD_SIZE && y < CHESSBOARD_SIZE && x >= 0 && y >= CHESSBOARD_SIZE)
	{
		current = board->getPieceUsingCoord(location);
		if (current) // if it reaches another piece
		{
			// if the piece is an enemy piece we add it to the available
			// moves and we break
			if (current->getColor() == board->getWhiteTurn())
			{
				availableMoves.push_back(Board::coordToString(location));
			}
			break;
		}
		else
		{
			// if the square is empty we add it as a possible location
			availableMoves.push_back(Board::coordToString(location));
		}

		// increases the locations
		location.x += x;
		location.y += y;
	}
}
