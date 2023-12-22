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
	// basic constructor
	Piece(bool _color, string _type) : color(_color), type(_type), hasMoved(false) {};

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

	/* This function gives you the hasMoved variable
	* @return hasMoved variable*/
	bool getHasMoved() const;

	/* This function sets the hasMoved variable to true*/
	void moved();

protected:
	bool color;
	string type;
	bool hasMoved; // can be used to check for castling

	/* *This function will try to go in a single direction until its not legal anymore(this helps develop the bishop, rook and queen)
	* @param board: the board that we want to check
	* @param location: the initial location of the piece
	* @param available moves: this will add to the vector
	* @param x: the amount we want to go up on the x scale
	* @param y: the amount we want to go up on the y scale*/
	void getDirection(const Board* board, Coord location, std::vector<std::string>& availableMoves, int x, int y) const;
};