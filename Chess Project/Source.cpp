/*
This file servers as an example of how to use Pipe.h file.
It is recommended to use the following code in your project,
in order to read and write information from and to the Backend
*/
#define _CRT_SECURE_NO_WARNINGS
#include "Board.h"
#include "Pipe.h"
#include <iostream>
#include <thread>

using std::cout;
using std::endl;
using std::string;


void main()
{



	srand(time_t(NULL));


	Pipe p;
	bool isConnect = p.connect();

	string ans;
	while (!isConnect)
	{
		cout << "cant connect to graphics" << endl;
		cout << "Do you try to connect again or exit? (0-try again, 1-exit)" << endl;
		std::cin >> ans;

		if (ans == "0")
		{
			cout << "trying connect again.." << endl;
			Sleep(5000);
			isConnect = p.connect();
		}
		else
		{
			p.close();
			return;
		}
	}


	char msgToGraphics[1024];
	// msgToGraphics should contain the board string accord the protocol
	// YOUR CODE

	char chessBoard[1024] = "rnbkqbnrpppppppp################################PPPPPPPPRNBKQBNR0";

	//char chessBoard[1024] = "#q#######################################K######################0";

	Board* board = new Board();
	board->stringToBoard(chessBoard);
	
	strcpy_s(msgToGraphics, chessBoard); // just example...


	p.sendMessageToGraphics(msgToGraphics);   // send the board string

	// get message from graphics
	string msgFromGraphics = p.getMessageFromGraphics();

	string from = "";
	string to = "";

	int retVal = 0;
	char msg[12] = {0};
	//board->
	while (msgFromGraphics != "quit")
	{
		// should handle the string the sent from graphics
		// according the protocol. Ex: e2e4           (move e2 to e4)
		from = std::string("") + msgFromGraphics[0] + msgFromGraphics[1];
		to = std::string("") + msgFromGraphics[2] + msgFromGraphics[3];
		retVal = board->movePiece(from, to);
		// YOUR CODE
		sprintf(msg, "%d", retVal);
		strcpy_s(msgToGraphics, msg); // msgToGraphics should contain the result of the operation

		/******* JUST FOR EREZ DEBUGGING ******/
		//int r = rand() % 10; // just for debugging......
		//msgToGraphics[0] = (char)(1 + '0');
		//msgToGraphics[1] = 0;
		/******* JUST FOR EREZ DEBUGGING ******/


		// return result to graphics		
		p.sendMessageToGraphics(msgToGraphics);

		// get message from graphics
		msgFromGraphics = p.getMessageFromGraphics();

	}
	delete board;
	p.close();
}