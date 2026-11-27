/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : FileWriter.cpp
Description : Saves A* path results as map text files
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "FileWriter.h"

#include <filesystem>
#include <fstream>

// Save last A* path as a map text file
bool FileWriter::SaveAStarPathResult(const std::string& strFileName,
                                     const DungeonMap& dungeonMap,
                                     const std::vector<Position>& vecAStarPath,
                                     std::string& strErrorMessage) const
{
    if (strFileName.empty())
    {
        strErrorMessage = "Enter an output filename.";
        return false;
    }

    // Need a loaded map and a path before saving
    if (!dungeonMap.IsLoaded())
    {
        strErrorMessage = "Load a valid map before saving an A* path result.";
        return false;
    }

    if (vecAStarPath.empty())
    {
        strErrorMessage = "Run A* successfully before saving a path result.";
        return false;
    }

    std::filesystem::path outputPath(strFileName);

    // Add txt when the user gives a name without an extension
    if (!outputPath.has_extension())
    {
        outputPath += ".txt";
    }

    std::ofstream outputFile(outputPath);

    if (!outputFile)
    {
        strErrorMessage = "Could not open output file: " + outputPath.string();
        return false;
    }

    std::vector<std::string> vecOutputRows = dungeonMap.GetRows();

    // keep s and x visible but items can turn into p
    for (const Position& pathPosition : vecAStarPath)
    {
        char& chTile = vecOutputRows[pathPosition.iRow][pathPosition.iColumn];

        if (chTile != 's' && chTile != 'x')
        {
            chTile = 'p';
        }
    }

    // Write rows back in normal map format
    for (const std::string& strRow : vecOutputRows)
    {
        outputFile << strRow << '\n';
    }

    return true;
}
