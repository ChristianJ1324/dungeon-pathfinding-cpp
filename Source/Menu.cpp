/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Menu.cpp
Description : Handles user menu choices and program flow
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Menu.h"

#include <algorithm>
#include <conio.h>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

const int KEY_ENTER = 13;
const int KEY_ESCAPE = 27;
const int KEY_SPECIAL = 224;
const int KEY_SPECIAL_ALT = 0;
const int KEY_ARROW_UP = 72;
const int KEY_ARROW_DOWN = 80;

void Menu::Run()
{
    bool bKeepRunning = true;

    while (bKeepRunning)
    {
        int iMenuChoice = GetMenuChoice();
        ClearConsole();

        switch (iMenuChoice)
        {
        case MENU_LOAD_MAP:
            LoadMap();
            break;
        case MENU_DISPLAY_MAP:
            DisplayMap();
            break;
        case MENU_DISPLAY_ADJACENCY_MATRIX:
            DisplayAdjacencyMatrix();
            break;
        case MENU_DISPLAY_ADJACENCY_LIST:
            DisplayAdjacencyList();
            break;
        case MENU_RUN_DFS:
            RunDepthFirstSearch();
            break;
        case MENU_RUN_BFS:
            RunBreadthFirstSearch();
            break;
        case MENU_RUN_A_STAR:
            RunAStarPathfinding();
            break;
        case MENU_SAVE_A_STAR_PATH:
            SaveAStarPathResult();
            break;
        case MENU_EXIT:
            bKeepRunning = false;
            std::cout << "Goodbye.\n";
            break;
        default:
            break;
        }

        if (bKeepRunning)
        {
            WaitForKey();
        }
    }
}

// Print menu choices
void Menu::DisplayMenu(int iSelectedOption) const
{
    std::vector<std::string> vecMenuOptions =
    {
        "Load map",
        "Display map",
        "Display adjacency matrix",
        "Display adjacency list",
        "Run DFS traversal",
        "Run BFS traversal",
        "Run A* pathfinding",
        "Save A* path result",
        "Exit"
    };

    std::cout << "Dungeon Pathfinder\n";
    std::cout << "Use arrow keys and Enter\n\n";

    for (int iOptionIndex = 0; iOptionIndex < static_cast<int>(vecMenuOptions.size()); ++iOptionIndex)
    {
        if (iOptionIndex == iSelectedOption)
        {
            std::cout << "> ";
        }
        else
        {
            std::cout << "  ";
        }

        std::cout << vecMenuOptions[iOptionIndex] << '\n';
    }
}

// Read one menu choice using arrow keys
int Menu::GetMenuChoice() const
{
    const std::vector<int> vecMenuValues =
    {
        MENU_LOAD_MAP,
        MENU_DISPLAY_MAP,
        MENU_DISPLAY_ADJACENCY_MATRIX,
        MENU_DISPLAY_ADJACENCY_LIST,
        MENU_RUN_DFS,
        MENU_RUN_BFS,
        MENU_RUN_A_STAR,
        MENU_SAVE_A_STAR_PATH,
        MENU_EXIT
    };

    int iSelectedOption = 0;

    while (true)
    {
        ClearConsole();
        DisplayMenu(iSelectedOption);

        int iKey = _getch();

        if (iKey == KEY_ENTER)
        {
            return vecMenuValues[iSelectedOption];
        }

        if (iKey == KEY_SPECIAL || iKey == KEY_SPECIAL_ALT)
        {
            iKey = _getch();

            if (iKey == KEY_ARROW_UP)
            {
                iSelectedOption = (iSelectedOption + static_cast<int>(vecMenuValues.size()) - 1) % static_cast<int>(vecMenuValues.size());
            }
            else if (iKey == KEY_ARROW_DOWN)
            {
                iSelectedOption = (iSelectedOption + 1) % static_cast<int>(vecMenuValues.size());
            }
        }
    }
}

// Clear console before showing the next screen
void Menu::ClearConsole() const
{
    std::system("cls");
}

// Pause after an action so output can be read
void Menu::WaitForKey() const
{
    std::cout << "\nPress any key to return to the menu...";
    _getch();
}

// Use arrow keys to pick from a list
int Menu::GetArrowSelection(const std::string& strTitle, const std::vector<std::string>& vecOptions) const
{
    if (vecOptions.empty())
    {
        return -1;
    }

    int iSelectedOption = 0;

    while (true)
    {
        ClearConsole();
        std::cout << strTitle << '\n';
        std::cout << "Use arrow keys and Enter";
        std::cout << "\nEsc cancels\n\n";

        for (int iOptionIndex = 0; iOptionIndex < static_cast<int>(vecOptions.size()); ++iOptionIndex)
        {
            if (iOptionIndex == iSelectedOption)
            {
                std::cout << "> ";
            }
            else
            {
                std::cout << "  ";
            }

            std::cout << vecOptions[iOptionIndex] << '\n';
        }

        int iKey = _getch();

        if (iKey == KEY_ENTER)
        {
            return iSelectedOption;
        }

        if (iKey == KEY_ESCAPE)
        {
            return -1;
        }

        if (iKey == KEY_SPECIAL || iKey == KEY_SPECIAL_ALT)
        {
            iKey = _getch();

            if (iKey == KEY_ARROW_UP)
            {
                iSelectedOption = (iSelectedOption + static_cast<int>(vecOptions.size()) - 1) % static_cast<int>(vecOptions.size());
            }
            else if (iKey == KEY_ARROW_DOWN)
            {
                iSelectedOption = (iSelectedOption + 1) % static_cast<int>(vecOptions.size());
            }
        }
    }
}

// Get map file paths from ExampleMaps
std::vector<std::string> Menu::GetExampleMapFiles() const
{
    std::vector<std::string> vecMapFiles;
    std::filesystem::path exampleMapFolder("ExampleMaps");

    if (!std::filesystem::exists(exampleMapFolder) || !std::filesystem::is_directory(exampleMapFolder))
    {
        return vecMapFiles;
    }

    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(exampleMapFolder))
    {
        if (!entry.is_regular_file())
        {
            continue;
        }

        const std::filesystem::path& filePath = entry.path();

        if (filePath.extension() == ".txt" && filePath.filename() != "MapInventory.txt")
        {
            vecMapFiles.push_back(filePath.string());
        }
    }

    std::sort(vecMapFiles.begin(), vecMapFiles.end());
    return vecMapFiles;
}

// Choose an example map or type another path
bool Menu::GetMapFileName(std::string& strFileName) const
{
    std::vector<std::string> vecMapFiles = GetExampleMapFiles();
    std::vector<std::string> vecMapOptions;

    for (const std::string& strMapFile : vecMapFiles)
    {
        vecMapOptions.push_back(std::filesystem::path(strMapFile).filename().string());
    }

    vecMapOptions.push_back("Enter custom file path");
    vecMapOptions.push_back("Cancel");

    int iSelectedMap = GetArrowSelection("Load Map", vecMapOptions);

    if (iSelectedMap == -1 || iSelectedMap == static_cast<int>(vecMapOptions.size()) - 1)
    {
        return false;
    }

    if (iSelectedMap == static_cast<int>(vecMapOptions.size()) - 2)
    {
        ClearConsole();
        std::cout << "Enter map filename: ";
        std::getline(std::cin, strFileName);
        return !strFileName.empty();
    }

    strFileName = vecMapFiles[iSelectedMap];
    return true;
}

// load map and reset
void Menu::LoadMap()
{
    std::string strFileName;

    if (!GetMapFileName(strFileName))
    {
        ClearConsole();
        std::cout << "Map loading cancelled.\n";
        return;
    }

    std::string strErrorMessage;
    ClearConsole();

    if (!m_mapLoader.LoadMapFromFile(strFileName, m_dungeonMap, strErrorMessage))
    {
        std::cout << "Map load failed: " << strErrorMessage << '\n';
        return;
    }

    // rebuild graph because map positions changed
    m_graph.BuildFromMap(m_dungeonMap);
    // clear old path so it cannot be saved by mistake
    m_pathFinder.ClearAStarPath();
    std::cout << "Map loaded successfully.\n";
    m_dungeonMap.Display();
}

void Menu::DisplayMap() const
{
    m_dungeonMap.Display();
}

void Menu::DisplayAdjacencyMatrix() const
{
    m_graph.DisplayAdjacencyMatrix();
}

void Menu::DisplayAdjacencyList() const
{
    m_graph.DisplayAdjacencyList();
}

void Menu::RunDepthFirstSearch() const
{
    if (!m_dungeonMap.IsLoaded())
    {
        std::cout << "Load a valid map before running DFS traversal.\n";
        return;
    }

    m_pathFinder.RunDepthFirstSearch(m_graph);
}

void Menu::RunBreadthFirstSearch() const
{
    if (!m_dungeonMap.IsLoaded())
    {
        std::cout << "Load a valid map before running BFS traversal.\n";
        return;
    }

    m_pathFinder.RunBreadthFirstSearch(m_graph);
}

void Menu::RunAStarPathfinding()
{
    m_pathFinder.RunAStarPathfinding(m_dungeonMap);
}

// save the last A* path to file
void Menu::SaveAStarPathResult() const
{
    std::cout << "Enter output filename or press Enter for AStarPathResult.txt: ";

    std::string strFileName;
    std::getline(std::cin, strFileName);

    if (strFileName.empty())
    {
        strFileName = "AStarPathResult";
    }

    std::string strErrorMessage;

    if (!m_fileWriter.SaveAStarPathResult(strFileName, m_dungeonMap, m_pathFinder.GetAStarPath(), strErrorMessage))
    {
        std::cout << strErrorMessage << '\n';
        return;
    }

    std::cout << "A* path result saved.\n";
}
