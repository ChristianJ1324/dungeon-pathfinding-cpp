/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Menu.h
Description : Declares the console menu controller
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include "DungeonMap.h"
#include "FileWriter.h"
#include "Graph.h"
#include "MapLoader.h"
#include "PathFinder.h"

#include <string>
#include <vector>

class Menu
{
public:
    void Run();

private:
    enum MenuOption
    {
        MENU_LOAD_MAP = 1,
        MENU_DISPLAY_MAP = 2,
        MENU_DISPLAY_ADJACENCY_MATRIX = 3,
        MENU_DISPLAY_ADJACENCY_LIST = 4,
        MENU_RUN_DFS = 5,
        MENU_RUN_BFS = 6,
        MENU_RUN_A_STAR = 7,
        MENU_SAVE_A_STAR_PATH = 8,
        MENU_EXIT = 9
    };

    // Prints menu options
    void DisplayMenu(int iSelectedOption) const;

    // Read one menu choice using arrow keys
    int GetMenuChoice() const;

    // Clears the console before drawing a fresh screen
    void ClearConsole() const;

    // Pause so the user can read output before going back
    void WaitForKey() const;

    // Reusable arrow key selector
    int GetArrowSelection(const std::string& strTitle, const std::vector<std::string>& vecOptions) const;

    // Find map files in the ExampleMaps folder
    std::vector<std::string> GetExampleMapFiles() const;

    // Lets the user pick an example map or type a custom path
    bool GetMapFileName(std::string& strFileName) const;

    // Loads a new map and resets state
    void LoadMap();

    // Asks DungeonMap to print the loaded map
    void DisplayMap() const;

    // Print the adjacency matrix
    void DisplayAdjacencyMatrix() const;

    // Print the adjacency list
    void DisplayAdjacencyList() const;

    // Run DFS after checking a map is loaded
    void RunDepthFirstSearch() const;

    // Run BFS the same way as DFS
    void RunBreadthFirstSearch() const;

    // starts A* for the loaded map
    void RunAStarPathfinding();

    // saves the latest A* path result
    void SaveAStarPathResult() const;

    DungeonMap m_dungeonMap;
    MapLoader m_mapLoader;
    Graph m_graph;
    PathFinder m_pathFinder;
    FileWriter m_fileWriter;
};
