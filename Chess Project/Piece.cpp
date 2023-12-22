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

bool Piece::getHasMoved() const
{
	return hasMoved;
}

void Piece::moved()
{
	hasMoved = true;
}

void Piece::getDirection(const Board* board, Coord location, std::vector<std::string>& availableMoves, int x, int y) const
{
	Piece* current = nullptr;
	// offset the location
	location.x += x;
	location.y += y;
	// loop while the location is still in range
	while (Board::inBoundries(location))
	{
		current = board->getPieceUsingCoord(location);
		if (current) // if it reaches another piece
		{
			// if the piece is an enemy piece we add it to the available
			// moves and we break
			if (current->getColor() != color)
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
