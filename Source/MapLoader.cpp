/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : MapLoader.cpp
Description : Loads and validates dungeon map text files
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "MapLoader.h"

#include <fstream>
#include <sstream>

// Read file then pass rows to dungeon map
bool MapLoader::LoadMapFromFile(const std::string& strFileName,
                                DungeonMap& dungeonMap,
                                std::string& strErrorMessage) const
{
    std::ifstream inputFile(strFileName);

    if (!inputFile)
    {
        strErrorMessage = "Could not open map file: " + strFileName;
        return false;
    }

    std::vector<std::string> vecRows;
    std::string strLine;

    while (std::getline(inputFile, strLine))
    {
        if (!strLine.empty() && strLine.back() == '\r')
        {
            strLine.pop_back();
        }

        vecRows.push_back(strLine);
    }

    Position startPosition;
    Position exitPosition;
    std::array<Position, DungeonMap::ITEM_COUNT> arrItemPositions;
    arrItemPositions.fill(Position());

    if (!ValidateRows(vecRows, strErrorMessage, startPosition, exitPosition, arrItemPositions))
    {
        return false;
    }

    dungeonMap.SetMapData(vecRows, startPosition, exitPosition, arrItemPositions);
    return true;
}

// Check rows and remember where the key tiles are
bool MapLoader::ValidateRows(const std::vector<std::string>& vecRows,
                             std::string& strErrorMessage,
                             Position& startPosition,
                             Position& exitPosition,
                             std::array<Position, DungeonMap::ITEM_COUNT>& arrItemPositions) const
{
    // stop at first problem
    if (vecRows.size() != static_cast<std::size_t>(DungeonMap::MAP_SIZE))
    {
        std::ostringstream outputMessage;
        outputMessage << "Map must contain exactly 20 rows. Found " << vecRows.size() << " rows.";
        strErrorMessage = outputMessage.str();
        return false;
    }

    int iStartCount = 0;
    int iExitCount = 0;
    std::array<int, DungeonMap::ITEM_COUNT> arrItemCounts;
    arrItemCounts.fill(0);

    // Count key tiles while checking every square
    for (int iRow = 0; iRow < DungeonMap::MAP_SIZE; ++iRow)
    {
        const std::string& strRow = vecRows[iRow];

        if (strRow.length() != static_cast<std::size_t>(DungeonMap::MAP_SIZE))
        {
            std::ostringstream outputMessage;
            outputMessage << "Row " << (iRow + 1) << " must contain exactly 20 characters. Found " << strRow.length() << ".";
            strErrorMessage = outputMessage.str();
            return false;
        }

        for (int iColumn = 0; iColumn < DungeonMap::MAP_SIZE; ++iColumn)
        {
            char chTile = strRow[iColumn];

            if (!IsValidTile(chTile))
            {
                std::ostringstream outputMessage;
                outputMessage << "Invalid tile '" << chTile << "' at row " << (iRow + 1)
                              << ", column " << (iColumn + 1) << ".";
                strErrorMessage = outputMessage.str();
                return false;
            }

            if (chTile == 's')
            {
                // count it so duplicate starts can be reported
                ++iStartCount;
                startPosition = Position(iRow, iColumn);
            }
            else if (chTile == 'x')
            {
                // count decides validity if there is more than one
                ++iExitCount;
                exitPosition = Position(iRow, iColumn);
            }
            else if (IsItemTile(chTile))
            {
                // item letters line up with array indexes
                int iItemIndex = chTile - 'a';
                ++arrItemCounts[iItemIndex];
                arrItemPositions[iItemIndex] = Position(iRow, iColumn);
            }
        }
    }

    // graph and A* need one start square
    if (iStartCount != 1)
    {
        std::ostringstream outputMessage;
        outputMessage << "Map must contain exactly one start tile 's'. Found " << iStartCount << ".";
        strErrorMessage = outputMessage.str();
        return false;
    }

    if (iExitCount != 1)
    {
        std::ostringstream outputMessage;
        outputMessage << "Map must contain exactly one exit tile 'x'. Found " << iExitCount << ".";
        strErrorMessage = outputMessage.str();
        return false;
    }

    for (int iItemIndex = 0; iItemIndex < DungeonMap::ITEM_COUNT; ++iItemIndex)
    {
        if (arrItemCounts[iItemIndex] != 1)
        {
            char chItemTile = static_cast<char>('a' + iItemIndex);
            std::ostringstream outputMessage;
            outputMessage << "Map must contain item tile '" << chItemTile << "' exactly once. Found "
                          << arrItemCounts[iItemIndex] << ".";
            strErrorMessage = outputMessage.str();
            return false;
        }
    }

    return true;
}

// p is allowed so saved path maps can still be opened
bool MapLoader::IsValidTile(char chTile) const
{
    return chTile == 'w' ||
           chTile == '.' ||
           chTile == 's' ||
           chTile == 'x' ||
           IsItemTile(chTile) ||
           chTile == 'p';
}

bool MapLoader::IsItemTile(char chTile) const
{
    return chTile >= 'a' && chTile <= 'j';
}