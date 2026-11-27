/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : DungeonMap.h
Description : Declares storage for loaded dungeon maps
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include "Position.h"
#include <array>
#include <string>
#include <vector>

class DungeonMap
{
public:
    static const int MAP_SIZE = 20;
    static const int ITEM_COUNT = 10;

    // Starts empty until the loader gives us a valid map
    DungeonMap();

    // Clear rows and positions before another map is loaded
    void Clear();

    // stores rows after map validation has already passed
    void SetMapData(const std::vector<std::string>& vecRows,
                    const Position& startPosition,
                    const Position& exitPosition,
                    const std::array<Position, ITEM_COUNT>& arrItemPositions);

    // true once a map has passed validation
    bool IsLoaded() const;

    // keeps callers from reading outside the fixed 20 by 20 grid
    bool IsInBounds(const Position& position) const;

    // A* can walk over anything except walls
    bool IsWalkable(const Position& position) const;

    // reads the raw map character at a checked position
    char GetTileAt(const Position& position) const;

    // used when printing or saving a copy of the map
    const std::vector<std::string>& GetRows() const;

    // start is shared by graph traversal and A*
    const Position& GetStartPosition() const;

    // A* searches toward this square
    const Position& GetExitPosition() const;

    // item positions stay in a through j order
    const std::array<Position, ITEM_COUNT>& GetItemPositions() const;

    // shows the loaded map exactly as stored
    void Display() const;

private:
    std::vector<std::string> m_vecRows;
    Position m_startPosition;
    Position m_exitPosition;
    std::array<Position, ITEM_COUNT> m_arrItemPositions;
    bool m_bIsLoaded;
};