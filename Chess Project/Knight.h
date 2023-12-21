#pragma once
#include "Piece.h"


class Knight : public Piece
{
public:
	// basic constructor
	Knight(bool _color, string _type) : Piece(_color, _type) {};

	/* *This function calculates what are the available options for the selected piece to go.
	* @param board: The board.
	* @return A list of all the available moves.*/
	virtual std::vector<std::string> getAvailableMoves(const Board* board, Coord location) const override;
private:
	/* *Gets a coord and checks if its a legal place for the knight to go
	* @return returns true if its a legal place for the knight to go*/
	bool checkSquare(const Board* board, Coord location) const;
};