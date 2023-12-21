#pragma once
#include "Piece.h"
#include "Rook.h"
#include "Bishop.h"


class Queen : public Rook, Bishop
{
public:
	/* *This function calculates what are the available options for the selected piece to go.
	* @param board: The board.
	* @return A list of all the available moves.*/
	virtual std::vector<std::string> getAvailableMoves(const Board* board, Coord location) const override;
};
