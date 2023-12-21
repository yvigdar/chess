#pragma once

#include "Piece.h"

class Pawn : public Piece
{
public:
	// basic constructor
	Pawn(bool _color, string _type) : Piece(_color, _type) {};

	/* *This function calculates what are the available options for the selected piece to go.
	* @param board: The board.
	* @return A list of all the available moves.*/
	virtual std::vector<std::string> getAvailableMoves(const Board* board, Coord location) const override;

	// the pawn will override this function because the squares he attacks are different then the squares
	// that he can move to
	virtual std::vector<std::string> getAttackedSquares(const Board* board, Coord location) const;
};
