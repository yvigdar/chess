#include "Pawn.h"

std::vector<std::string> Pawn::getAvailableMoves(const Board* board, Coord location) const
{
    std::vector<std::string> availableMoves;
    std::vector<std::string> attackedSquares;

    // checks in which direction the pawn should be moving
    int startingRow = getColor() ? 1 : 6;
    Coord doubleJump = getColor() ? Coord(location.x, location.y + 2) : Coord(location.x, location.y - 2);
    Coord jump = getColor() ? Coord(location.x, location.y + 1) : Coord(location.x, location.y - 1);

    // if its the pawns first move and that spot is empty and its not outside the map he can move 2 forward(forward is dependant on if he is
    // black or white)
    if (startingRow == location.y && board->isEmpty(jump) && board->isEmpty(doubleJump) && Board::inBoundries(jump))
    {
        availableMoves.push_back(Board::coordToString(doubleJump));
    }

    // if the pawn tries to jump normally and the spot is empty and its in the range then it will move
    if (board->isEmpty(jump) && Board::inBoundries(jump))
    {
        availableMoves.push_back(Board::coordToString(jump));
    }


    attackedSquares = getAttackedSquares(board, location);
    // the pawn can also move to its attacked squares
    // adds the entire attacked squares vector to this one
    availableMoves.insert(availableMoves.end(), attackedSquares.begin(), attackedSquares.end());

    return availableMoves;
}

std::vector<std::string> Pawn::getAttackedSquares(const Board* board, Coord location) const
{
    std::vector<std::string> attackSquares;
    Coord newCoord;
    
    // this will set the direction of the pawn depending on its color
    int colorMultiplier = getColor() ? 1 : -1;
    int xValues[] = { -1, 1 };

    for (int cur : xValues)
    {
        newCoord = Coord(location.x + cur, location.y + colorMultiplier);
        // checks if the new coord is on the board and if its not empty
        if (!board->isEmpty(newCoord) && board->getPieceUsingCoord(newCoord)->getColor() == board->getWhiteTurn() && Board::inBoundries(location))
        {
            // add it to the attack squares
            attackSquares.push_back(Board::coordToString(newCoord));
        }
    }

    return attackSquares;
}
