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
			current = getPieceUsingCoord(Coord(j, i));

			if (current) // if current is not empty
			{
				result += current->getType()[0]; // first letter of the type
			}
			else
			{
				result += "#";
			}
			
		}
	}
	result += whiteTurn ? "0" : "1"; // add the turn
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

void Board::stringToBoard(string str1)
{
	int index;
	char lowerLetter;
	char letter;
	bool color;
	

	int i = 0;
	int j = 0;
	// loop through the board
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			index = i * CHESSBOARD_SIZE + j;
			if (index >= str1.length())
			{
				return; // stop the function if you run out of chars before the loop ended
			}

			letter = str1[index];
			color = islower(str1[i * CHESSBOARD_SIZE + j]);

			// otherwise find the type
			// and make sure its white or black depending on the case
			lowerLetter = tolower(str1[i * CHESSBOARD_SIZE + j]);
			switch (lowerLetter)
			{
			case 'r':
				board[i][j] = new Rook(color, std::string("") + letter); // convert the char to a string
				break;
			case 'n':
				board[i][j] = new Knight(color, std::string("") + letter);
				break;
			case 'b':
				board[i][j] = new Bishop(color, std::string("") + letter);
				break;
			case 'p':
				board[i][j] = new Pawn(color, std::string("") + letter);
				break;
			case 'q':
				board[i][j] = new Queen(color, std::string("") + letter);
				break;
			case 'k':
				board[i][j] = new King(color, std::string("") + letter);
				break;
			}
		}
	}
}

string Board::coordToString(Coord coord)
{
	string result = "";
	result += coord.x + 'a'; // get the letter
	result += '1' + (CHESSBOARD_SIZE - coord.y - 1); // convert from the top left to the bottom left

	return result;
}

Coord Board::stringToCoord(string location)
{
	if (location.length() != 2)
	{
		return Coord(); // invalid coord
	}

	char x = tolower(location[0]); // make sure the letter in lower
	char y = location[1];

	if (isalpha(x) && isdigit(y)) // make sure the coord is valid
	{
		int x1 = x - 'a'; // convert the char to an index
		int y1 = y - '1'; // Convert the digit to an index

		// calculate the position from the top left
		// because chess coords work from the bottom left
		y1 = CHESSBOARD_SIZE - 1 - y1;
		return Coord(x1, y1);
	}

	return Coord(); // invalid coord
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
	Piece* checkPiece;
	Piece* checkColor;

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

		checkColor = getPieceUsingString(toCoord);
		if (checkColor && checkColor->getColor() != whiteTurn)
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
			board[_fromCoord.y][_fromCoord.x] = nullptr;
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
		// check if the current is the king: we check this for castles and checks if the king still hasnt moved
		else if ((current->getType() == "k" || current->getType() == "K") && !current->getHasMoved())
		{
			std::vector<std::string> checkSpots;
			if (toCoord == "g8")
			{
				checkPiece = getPieceUsingString("h8");
				if (checkPiece && checkPiece->getType() == "r" && !checkPiece->getHasMoved())
				{
					checkSpots.push_back("e8");
					checkSpots.push_back("f8");
					checkSpots.push_back("g8");
					checkSpots.push_back("h8");

				}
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

	current->moved(); // tells the current piece that it moved
	whiteTurn = !whiteTurn; // change the turn
	
	// checks if we checked the enemy players king
	if (checkForChecks())
	{
		if (checkCheckmates()) // checks if we checkmated the other player
		{
			return 8;
		}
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

	std::vector<std::string> locationList;
	locationList.push_back(kingsLocation);

	// check if the kings square is attacked
	return isAttacked(locationList);
}

bool Board::checkCheckmates() const
{
	string kingsLocation = getKingsLocation();
	Coord c = stringToCoord(kingsLocation);
	std::vector<std::string> list = board[c.y][c.x]->getAvailableMoves(this, c);
	std::vector<std::string> moves;
	Coord originalSquare;
	Coord newSquare;
	Piece* current = nullptr;
	Piece* temp = nullptr;
	int i = 0, j = 0, k = 0;

	Piece* boardCopy[CHESSBOARD_SIZE][CHESSBOARD_SIZE] = { 0 };
	for (int i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (int j = 0; j < CHESSBOARD_SIZE; j++)
		{
			boardCopy[i][j] = board[i][j];
		}
	}
	
	if (!isAttacked(list))
	{
		return false;
	}
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			originalSquare = Coord(i, j);
			current = getPieceUsingCoord(originalSquare);
			if (!current || current && current->getColor() == whiteTurn)
			{
				continue;
			}
			moves = current->getAvailableMoves(this, originalSquare);
			for (k = 0; k < moves.size(); k++)
			{
				newSquare = stringToCoord(moves[k]);
				temp = getPieceUsingCoord(newSquare);
				boardCopy[newSquare.y][newSquare.x] = getPieceUsingCoord(originalSquare);
				boardCopy[originalSquare.y][originalSquare.x] = nullptr;
				if (!checkForChecks())
				{
					boardCopy[originalSquare.y][originalSquare.x] = getPieceUsingCoord(newSquare);
					boardCopy[newSquare.y][newSquare.x] = temp;
					return false;
				}
				boardCopy[originalSquare.y][originalSquare.x] = getPieceUsingCoord(newSquare);
				boardCopy[newSquare.y][newSquare.x] = temp;
			}
		}
	}
	return true;
}


bool Board::isAttacked(std::vector<std::string>& coords) const
{
	std::set<std::string> coordsSet(coords.begin(), coords.end()); // add all the vector to the set
	int j = 0;
	int i = 0;
	Piece* current;
	std::vector<std::string> currentAttackedSquares;
	
	// loop through the whole board
	for (i = 0; i < CHESSBOARD_SIZE; i++)
	{
		for (j = 0; j < CHESSBOARD_SIZE; j++)
		{
			current = getPieceUsingCoord(Coord(i, j));
			if (!current) // if the current cell is empty go to the next square
			{
				continue;
			}

			currentAttackedSquares = current->getAttackedSquares(this, Coord(i, j));

			// checking if the squares are getting attacked by this piece
			for (const std::string& attackedCoord : currentAttackedSquares)
			{
				coordsSet.erase(attackedCoord); // removing it from the set
			}
		}
	}
	return coordsSet.empty(); // if the set is empty then all of its coords are attacked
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
			if (currentPiece && (currentPiece->getType() == "k" || currentPiece->getType() == "K") && currentPiece->getColor() == !whiteTurn)
			{
				return coordToString(Coord(i, j)); // convert the coord to a string
			}
		}
	}
	return "";
}

bool Board::isEmpty(Coord coord) const
{
	return board[coord.y][coord.x] == nullptr; // this will check if this specific coord does not equal nullptr
}

bool Board::inBoundries(Coord coord)
{
	if (coord.x >= 0 && coord.y >= 0 && coord.x < CHESSBOARD_SIZE && coord.y < CHESSBOARD_SIZE)
	{
		return true;
	}
	return false;
}
