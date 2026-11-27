/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : DungeonMap.cpp
Description : Stores loaded map rows and key tile positions
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "DungeonMap.h"
#include <iostream>

// start empty so can check if a map is loaded before trying to use it
DungeonMap::DungeonMap()
    : m_bIsLoaded(false)
{
    Clear();
}

// reset everything that depends on the loaded map
void DungeonMap::Clear()
{
    m_vecRows.clear();
    m_startPosition = Position();
    m_exitPosition = Position();
    m_arrItemPositions.fill(Position());
    m_bIsLoaded = false;
}

// Copy in the validated map rows and the positions found by loader
void DungeonMap::SetMapData(const std::vector<std::string>& vecRows,
                            const Position& startPosition,
                            const Position& exitPosition,
                            const std::array<Position, ITEM_COUNT>& arrItemPositions)
{
    m_vecRows = vecRows;
    m_startPosition = startPosition;
    m_exitPosition = exitPosition;
    m_arrItemPositions = arrItemPositions;
    m_bIsLoaded = true;
}

bool DungeonMap::IsLoaded() const
{
    return m_bIsLoaded;
}

// route map access so row and column checks stay consistent
bool DungeonMap::IsInBounds(const Position& position) const
{
    return position.iRow >= 0 &&
           position.iRow < MAP_SIZE &&
           position.iColumn >= 0 &&
           position.iColumn < MAP_SIZE;
}

// A* can step on items and path markers but not walls
bool DungeonMap::IsWalkable(const Position& position) const
{
    if (!IsLoaded() || !IsInBounds(position))
    {
        return false;
    }

    // items are walkable for A*
    return GetTileAt(position) != 'w';
}

// Return empty char when caller asks for a bad square
char DungeonMap::GetTileAt(const Position& position) const
{
    if (!IsLoaded() || !IsInBounds(position))
    {
        return '\0';
    }

    return m_vecRows[position.iRow][position.iColumn];
}

// Writer and path display get a copy of the original rows
const std::vector<std::string>& DungeonMap::GetRows() const
{
    return m_vecRows;
}

// Graph traversal and A* both begin from the loaded start square
const Position& DungeonMap::GetStartPosition() const
{
    return m_startPosition;
}

// A* searches toward the loaded exit square
const Position& DungeonMap::GetExitPosition() const
{
    return m_exitPosition;
}

// items stored from a through j
const std::array<Position, DungeonMap::ITEM_COUNT>& DungeonMap::GetItemPositions() const
{
    return m_arrItemPositions;
}

// print stored rows
void DungeonMap::Display() const
{
    if (!IsLoaded())
    {
        std::cout << "No map is currently loaded.\n";
        return;
    }

    for (const std::string& strRow : m_vecRows)
    {
        std::cout << strRow << '\n';
    }
}