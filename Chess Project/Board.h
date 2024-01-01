#pragma once

#define CHESSBOARD_SIZE 8

#include <iostream>
#include <set>
#include <vector>
#include "Coord.h"
#include "Piece.h"

using std::string;

class Piece;


class Board
{
public:
	Board();
	~Board();

	/* *This function turns the board into a string for the front-end*/
	string boardToString() const;


	/*This function deallocates and resets the whole board*/
	void deallocateBoard();


	/* *Takes a string and modifies the board accordingly
	* @param str the string you want to convert to a board*/
	void stringToBoard(string str1);

	/* *This function moves a piece from a coord to another coord
	* @param fromCoord: the intial place of your coord
	* @param toCoord: the spot that you want to move your piece to
	* @return returns an error code or 0 if it works*/
	int movePiece(string fromCoord, string toCoord);

	/* *This function converts a coord to a string
	* @param coord: the coord you want to convert
	* @return returns the string of the coord*/
	static string coordToString(Coord coord);

	/* This function converts a string to a coord
	* @param location: the string you want to convert
	* @return returns the coord of the string*/
	static Coord stringToCoord(string location);

	/* *Takes a coords vector and checks if the coord is there
	* @param coords: the coords you have
	* @param coord: the coord you want to check
	* @returns true if the bool is there false if it isnt*/
	static bool checkCoordInCoords(const std::vector<std::string>& coords, std::string coord);

	/* *This function gets a piece using a specific coord
	* @param coord: the coord that you want to get
	* @return returns the piece that is on that square or null if empty*/
	Piece* getPieceUsingCoord(Coord coord) const;

	/* *This function gets a piece using a specific string
	* @param coord: the coord that you want to get
	* @return returns the piece that is on that square or null if empty*/
	Piece* getPieceUsingString(string coord) const;

	/* This function returns a whiteTurn
	* @return returns the turn */
	bool getWhiteTurn() const;

	/* *This function checks a square is empty
	* @param coord: the coord we wanna check
	* @return returns true or false depending on if the square is empty or not*/
	bool isEmpty(Coord coord) const;

	/* *This function checks if the given coord is in the chessboard boundries
	* @param coord: the coord you wanna check
	* @return returns true if its in the chessboard boundries*/
	static bool inBoundries(Coord coord);

private:
	// checks if its whitesTurn
	bool whiteTurn;
	// The board itself
	Piece* board[CHESSBOARD_SIZE][CHESSBOARD_SIZE];

	/* This function starts up the board with all the pieces in the correct spot*/
	void initializeBoard();

	/* *This function checks if the opponents pieces have a check on ours
	* @return returns true if there are checks*/
	bool checkForChecks() const;


	/* Checks for checkmates on the king
	* @returns true if there are checkmates
	* Side Note: this cant be a const because it changes the board temporarly*/
	bool checkCheckmates();


	/* This function checks if the given coords are attacked
	* @param vector string: the list of coords that you want
	* @return returns true if all the coords are attacked*/
	bool isAttacked(std::vector<std::string>& coords) const;

	/* *Gets the current players' king location
	* @return returns the string that the king is on*/
	string getKingsLocation() const;

};