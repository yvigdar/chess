#include "Board.h"
#include "Bishop.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Queen.h"
#include "Rook.h"

Board::Board()
{
	whiteTurn = true;
	initializeBoard();
}

Board::~Board()
{
	deallocateBoard();
}

string Board::boardToString() const
{
	string result = "";
	Piece* current = nullptr;
	int i = 0;
	int j = 0;
	
	// loop through the board
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			current = getPieceUsingCoord(Coord(i, j));
			result += current->getType()[0]; // first letter of the type

			result += " ";
		}
		result += "\n";
	}

	return result;
}

void Board::deallocateBoard()
{
	int i = 0;
	int j = 0;

	// loop through the board
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			// check if the square isnt empty
			if (!isEmpty(Coord(i, j)))
			{
				// deallocate the memory
				delete getPieceUsingCoord(Coord(i, j));
			}
		}
	}
}

void Board::stringToBoard(string str)
{
	int i = 0;
	int j = 0;
	bool color = false;
	string letter = "";
	// loop through the board
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			// if the current char doesnt exist(string has ended)
			if (!str[i + j])
			{
				return; // stop the loop
			}
			
			color = !islower(str[i + j]);
			letter = str[i + j];
			// otherwise find the type
			// and make sure its white or black depending on the case
			switch (tolower(str[i + j]))
			{
			case 'r':
				board[j][i] = new Rook(color, letter);
				break;
			case 'n':
				board[j][i] = new Knight(color, letter);
				break;
			case 'b':
				board[j][i] = new Bishop(color, letter);
				break;
			case 'p':
				board[j][i] = new Pawn(color, letter);
				break;
			case 'q':
				board[j][i] = new Queen(color, letter);
				break;
			case 'k':
				board[j][i] = new King(color, letter);
				break;
			}
		}
	}
}

string Board::coordToString(Coord coord)
{
	string result = "";
	result += coord.x + 'a'; // get the letter
	result += coord.y + 1; // add 1 so it wouldnt be an index

	return result;
}

Coord Board::stringToCoord(string location)
{
	int x = location[0];
	int y = location[1];

	if (std::isalpha(x)) // check if the user inputed a letter
	{
		x = std::tolower(x); // make sure the letter is lowercase
		x -= 'a'; // change the string to int

		y--; // change the y from a number to an index

		// return the final coord
		return Coord(x, y);
	}
	else
	{
		return Coord();
	}
}

bool Board::checkCoordInCoords(const std::vector<std::string>& coords, std::string coord)
{
	if (std::find(coords.begin(), coords.end(), coord) != coords.end()) // checks if it found the coord
	{
		return true; // if it has return true
	}
	return false; // if not return false
}

void Board::initializeBoard()
{
	int i = 0;
	int j = 0;
	// loop through the board
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			board[i][j] = nullptr;
		}
	}
}

Piece* Board::getPieceUsingCoord(Coord coord) const
{
	if (isEmpty(coord))
	{
		return nullptr;
	}
	
	return board[coord.y][coord.x];
}

Piece* Board::getPieceUsingString(string coord) const
{
	return getPieceUsingCoord(stringToCoord(coord));
}

bool Board::getWhiteTurn() const
{
	return whiteTurn;
}

int Board::movePiece(string fromCoord, string toCoord)
{
	Piece* current = getPieceUsingString(fromCoord);
	Piece* check;

	if (current && current->getColor() != whiteTurn)
	{
		// if the destination is out of boundries
		if (!inBoundries(stringToCoord(toCoord)))
		{
			return 5; // out of boundries
		}
		if (fromCoord == toCoord)
		{
			return 7; // same source and dest
		}

		check = getPieceUsingString(toCoord);
		if (check && check->getColor() != whiteTurn)
		{
			// destination already has a piece of our color
			return 3;
		}
		// check if the move the player chosen is an available move
		if (checkCoordInCoords(current->getAvailableMoves(this, stringToCoord(fromCoord)), toCoord))
		{
			Coord _toCoord = stringToCoord(toCoord);
			Coord _fromCoord = stringToCoord(fromCoord);

			// save the piece that we are about to eat
			Piece* save = board[_toCoord.y][_toCoord.x];

			// try to move the piece
			board[_fromCoord.y][_fromCoord.x] = 0;
			board[_toCoord.y][_toCoord.x] = current;

			// check if there are any checks on the king
			if (checkForChecks())
			{
				// return to the previous board
				board[_fromCoord.y][_fromCoord.x] = current;
				board[_toCoord.y][_toCoord.x] = save;

				// makes a check
				return 4;
			}
			else if(save)
			{
				// if save doesnt equal null
				// deallocate save
				delete save;
			}
		}
		else
		{
			return 6; // illegal move
		}
	}
	else
	{
		return 2; // no piece found
	}
	whiteTurn = !whiteTurn; // change the turn
	
	// checks if we checked the enemy players king
	if (checkForChecks())
	{
		return 1;
	}

	return 0;
}

bool Board::checkForChecks() const
{
	int i = 0;
	int j = 0;
	string kingsLocation = getKingsLocation();
	// check if the king is on the screen (the king will not be on the screen while debugging)
	if (kingsLocation == "")
	{
		return false;
	}

	Piece* current = nullptr;
	// loop through the board
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			// if the square is not empty
			// and the currents piece color is the opposite side color
			// and the current piece is aiming at the king then there is a check
			current = getPieceUsingCoord(Coord(i, j));
			if (current && current->getColor() == whiteTurn && checkCoordInCoords(current->getAttackedSquares(this, Coord(i, j)), kingsLocation))
			{
				return true;
			}
		}
	}
	return false; // if no piece is aiming at the 
}

string Board::getKingsLocation() const
{
	int i = 0;
	int j = 0;
	Piece* currentPiece = nullptr;
	// loop through the chessboard
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			currentPiece = getPieceUsingCoord(Coord(i, j));// get the piece using the current coord

			// checks if the piece is the king and is the same color as the persons turn
			if (currentPiece->getType() == "king" && currentPiece->getColor() == !whiteTurn)
			{
				return coordToString(Coord(i, j)); // convert the coord to a string
			}
		}
	}
	return "";
}

bool Board::isEmpty(Coord coord) const
{
	return board[coord.y][coord.x]; // this will check if this specific coord does not equal nullptr
}

bool Board::inBoundries(Coord coord)
{
	if (coord.x >= 0 && coord.y >= 0 && coord.x < CHESSBOARD_SIZE && coord.y < CHESSBOARD_SIZE)
	{
		return true;
	}
	return false;
}
