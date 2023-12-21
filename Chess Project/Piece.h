#pragma once

#include <iostream>
#include <vector>
#include "Board.h"
#include "Coord.h"

using std::string;

class Board;

class Piece
{
public:
	
	/* *This function calculates what are the available options for the selected piece to go.
	* @param board: The board.
	* @param location: The location of the coord in the board
	* @return A list of all the available moves.
	*/
	virtual std::vector<std::string> getAvailableMoves(const Board* board, Coord location) const = 0;


	/* *This function checks where the squares are attacking
	* @param 
	* @return A list of all attacked squares
	*/
	virtual std::vector<std::string> getAttackedSquares(const Board* board, Coord location) const;


	/* *This function gives you the color of the piece.
	* @return returns true if the piece is black, returns false if the piece is white.
	*/
	bool getColor() const;

	/* *This function gives you the type of the piece
	* @return returns the type of the piece.
	*/
	string getType() const;


protected:
	bool color;
	string type;
};