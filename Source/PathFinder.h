/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : PathFinder.h
Description : Declares traversal and pathfinding functions
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include "DungeonMap.h"

#include <vector>

class Graph;

class PathFinder
{
public:
    // Runs DFS on the item graph and shows the result
    void RunDepthFirstSearch(const Graph& graph) const;

    // Runs BFS the same as DFS
    void RunBreadthFirstSearch(const Graph& graph) const;

    // Finds a grid path from the start to the exit
    bool RunAStarPathfinding(const DungeonMap& dungeonMap);

    // Removes the stored A* path
    void ClearAStarPath();

    // Tell menu if saving is allowed
    bool HasAStarPath() const;

    // Gives the latest A* path to FileWriter
    const std::vector<Position>& GetAStarPath() const;

private:
    struct PathNode
    {
        double dFCost;
        double dGCost;
        double dHCost;
        Position parentPosition;
        bool bIsClosed;
    };

    // Checks if A* is allowed to step onto a neighbour
    bool CanMoveToNeighbour(const DungeonMap& dungeonMap,
                            const Position& currentPosition,
                            const Position& neighbourPosition) const;

    // Gets the movement cost for one A* step
    double GetMovementCost(const Position& currentPosition, const Position& neighbourPosition) const;

    // Gets the heuristic estimate between two squares
    double GetManhattanDistance(const Position& firstPosition, const Position& secondPosition) const;

    // Rebuilds the path by following parent positions
    std::vector<Position> BuildPath(const Position& exitPosition,
                                    const PathNode arrPathNodes[DungeonMap::MAP_SIZE][DungeonMap::MAP_SIZE]) const;

    // Prints the path on a copy of the map
    void DisplayPathMap(const DungeonMap& dungeonMap, const std::vector<Position>& vecPath) const;

    std::vector<Position> m_vecLastAStarPath;
};