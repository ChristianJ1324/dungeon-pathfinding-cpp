/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : MapLoader.h
Description : Declares dungeon map loading and validation
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include "DungeonMap.h"

#include <array>
#include <string>
#include <vector>

class MapLoader
{
public:
    // Open map and fill dungeon map if it is valid
    bool LoadMapFromFile(const std::string& strFileName,
                         DungeonMap& dungeonMap,
                         std::string& strErrorMessage) const;

private:
    // Validates loaded rows and records start, exit, and item positions
    bool ValidateRows(const std::vector<std::string>& vecRows,
                      std::string& strErrorMessage,
                      Position& startPosition,
                      Position& exitPosition,
                      std::array<Position, DungeonMap::ITEM_COUNT>& arrItemPositions) const;

    // checks if a symbol can appear in a map file
    bool IsValidTile(char chTile) const;

    // checks if a symbol should be counted as an item
    bool IsItemTile(char chTile) const;
};