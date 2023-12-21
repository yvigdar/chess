#pragma once

// this will be how we will manage coordinates on the screen
struct Coord
{
    int x;
    int y;

    // simple constructors
    Coord() : x(0), y(0) {}
    Coord(int _x, int _y) : x(_x), y(_y) {}
};