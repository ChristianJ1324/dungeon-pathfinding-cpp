/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : FileWriter.h
Description : Declares saving for A* results
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include "DungeonMap.h"
#include <string>
#include <vector>

class FileWriter
{
public:
    // writes a map copy with the A* path marked on it
    bool SaveAStarPathResult(const std::string& strFileName,
                             const DungeonMap& dungeonMap,
                             const std::vector<Position>& vecAStarPath,
                             std::string& strErrorMessage) const;
};