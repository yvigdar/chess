#pragma once
#include "Piece.h"


class Bishop : public Piece
{
public:
	// basic constructor
	Bishop(bool _color, string _type) : Piece(_color, _type) {};
	/* *This function calculates what are the available options for the selected piece to go.
	* @param board: The board.
	* @return A list of all the available moves.*/
	virtual std::vector<std::string> getAvailableMoves(const Board* board, Coord location) const override;
};