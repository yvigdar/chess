#pragma once
#include "Piece.h"


class Bishop : public Piece
{
public:
	/* *This function calculates what are the available options for the selected piece to go.
	* @param board: The board.
	* @return A list of all the available moves.*/
	virtual std::vector<std::string> getAvailableMoves(const Board* board, Coord location) const override;

private:
	/* *This function will check all the available moves the bishop has in 1 direction angle
	* @param board: the board that we want to check
	* @param location: the initial location of the piece
	* @param available moves: this will add to the vector
	* @param x: the amount we want to go up on the x scale
	* @param y: the amount we want to go up on the y scale*/
	void getDiagonal(const Board* board, Coord location, std::vector<std::string>& availableMoves, int x, int y) const;
};