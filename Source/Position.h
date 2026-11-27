/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Position.h
Description : Stores one map grid position
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

struct Position
{
    int iRow;
    int iColumn;

    // Start invalid until a real square is assigned
    Position()
        : iRow(-1),
          iColumn(-1)
    {
    }

    // Store a known row and column
    Position(int iNewRow, int iNewColumn)
        : iRow(iNewRow),
          iColumn(iNewColumn)
    {
    }

    // Check if this points to a real square
    bool IsValid() const
    {
        return iRow >= 0 && iColumn >= 0;
    }

    // Compare row and column together
    bool operator==(const Position& otherPosition) const
    {
        return iRow == otherPosition.iRow && iColumn == otherPosition.iColumn;
    }
};