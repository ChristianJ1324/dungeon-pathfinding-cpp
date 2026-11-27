/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : PathFinder.cpp
Description : Runs traversal and pathfinding
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "PathFinder.h"
#include "Graph.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

// Default cost before A* reaches a square
const double UNREACHED_COST = (std::numeric_limits<double>::max)();

// Open list only needs the position and sort costs
struct OpenNode
{
    Position position;
    double dFCost;
    double dHCost;
};

// Lower F cost gets checked first
struct CompareOpenNode
{
    bool operator()(const OpenNode& firstNode, const OpenNode& secondNode) const
    {
        if (firstNode.dFCost == secondNode.dFCost)
        {
            return firstNode.dHCost > secondNode.dHCost;
        }

        return firstNode.dFCost > secondNode.dFCost;
    }
};

// All eight neighbour directions including diagonals
const int ARR_NEIGHBOUR_DIRECTIONS[8][2] =
{
    { -1, -1 },
    { -1, 0 },
    { -1, 1 },
    { 0, -1 },
    { 0, 1 },
    { 1, -1 },
    { 1, 0 },
    { 1, 1 }
};

// Run graph DFS and print the order
void PathFinder::RunDepthFirstSearch(const Graph& graph) const
{
    graph.DisplayTraversalOrder(graph.GetDepthFirstTraversalOrder(), "DFS traversal");
}

// Run graph BFS and print the order
void PathFinder::RunBreadthFirstSearch(const Graph& graph) const
{
    graph.DisplayTraversalOrder(graph.GetBreadthFirstTraversalOrder(), "BFS traversal");
}

// Run A* from start to exit on the map grid
bool PathFinder::RunAStarPathfinding(const DungeonMap& dungeonMap)
{
    // Clear old path so failed runs cannot save stale data
    m_vecLastAStarPath.clear();

    if (!dungeonMap.IsLoaded())
    {
        std::cout << "Load a valid map before running A* pathfinding.\n";
        return false;
    }

    PathNode arrPathNodes[DungeonMap::MAP_SIZE][DungeonMap::MAP_SIZE];

    // Set every square to its starting A* state
    for (int iRow = 0; iRow < DungeonMap::MAP_SIZE; ++iRow)
    {
        for (int iColumn = 0; iColumn < DungeonMap::MAP_SIZE; ++iColumn)
        {
            arrPathNodes[iRow][iColumn].dFCost = UNREACHED_COST;
            arrPathNodes[iRow][iColumn].dGCost = UNREACHED_COST;
            arrPathNodes[iRow][iColumn].dHCost = 0.0;
            arrPathNodes[iRow][iColumn].parentPosition = Position();
            arrPathNodes[iRow][iColumn].bIsClosed = false;
        }
    }

    const Position& startPosition = dungeonMap.GetStartPosition();
    const Position& exitPosition = dungeonMap.GetExitPosition();

    // Priority queue is the A* open list
    std::priority_queue<OpenNode, std::vector<OpenNode>, CompareOpenNode> openNodes;

    arrPathNodes[startPosition.iRow][startPosition.iColumn].dGCost = 0.0;
    arrPathNodes[startPosition.iRow][startPosition.iColumn].dHCost = GetManhattanDistance(startPosition, exitPosition);
    arrPathNodes[startPosition.iRow][startPosition.iColumn].dFCost = arrPathNodes[startPosition.iRow][startPosition.iColumn].dHCost;

    // Add s as the first square to search from
    openNodes.push({ startPosition,
                     arrPathNodes[startPosition.iRow][startPosition.iColumn].dFCost,
                     arrPathNodes[startPosition.iRow][startPosition.iColumn].dHCost });

    while (!openNodes.empty())
    {
        OpenNode currentOpenNode = openNodes.top();
        openNodes.pop();

        const Position currentPosition = currentOpenNode.position;
        PathNode& currentPathNode = arrPathNodes[currentPosition.iRow][currentPosition.iColumn];

        if (currentPathNode.bIsClosed)
        {
            // Skip stale queue entries
            continue;
        }

        currentPathNode.bIsClosed = true;

        if (currentPosition == exitPosition)
        {
            // Keep searching because diagonals make Manhattan overestimate sometimes
            continue;
        }

        for (const auto& arrDirection : ARR_NEIGHBOUR_DIRECTIONS)
        {
            Position neighbourPosition(currentPosition.iRow + arrDirection[0],
                                       currentPosition.iColumn + arrDirection[1]);

            // Reject bad squares before touching their path data
            if (!CanMoveToNeighbour(dungeonMap, currentPosition, neighbourPosition))
            {
                continue;
            }

            PathNode& neighbourPathNode = arrPathNodes[neighbourPosition.iRow][neighbourPosition.iColumn];

            double dNewGCost = currentPathNode.dGCost + GetMovementCost(currentPosition, neighbourPosition);

            // Only keep the route if it improves G cost
            if (dNewGCost < neighbourPathNode.dGCost)
            {
                // Update this square with its better parent
                neighbourPathNode.dGCost = dNewGCost;
                neighbourPathNode.dHCost = GetManhattanDistance(neighbourPosition, exitPosition);
                neighbourPathNode.dFCost = neighbourPathNode.dGCost + neighbourPathNode.dHCost;
                neighbourPathNode.parentPosition = currentPosition;
                neighbourPathNode.bIsClosed = false;

                openNodes.push({ neighbourPosition,
                                 neighbourPathNode.dFCost,
                                 neighbourPathNode.dHCost });
            }
        }
    }

    const PathNode& exitPathNode = arrPathNodes[exitPosition.iRow][exitPosition.iColumn];

    if (exitPathNode.dGCost != UNREACHED_COST)
    {
        // Follow parents back to build the final path
        m_vecLastAStarPath = BuildPath(exitPosition, arrPathNodes);
        std::cout << "A* path found. Path length: " << m_vecLastAStarPath.size() << " squares.\n";
        DisplayPathMap(dungeonMap, m_vecLastAStarPath);
        return true;
    }

    std::cout << "No A* path could be found from the start to the exit.\n";
    return false;
}

// Menu uses this to know if save should work
bool PathFinder::HasAStarPath() const
{
    return !m_vecLastAStarPath.empty();
}

// Remove old route when map changes
void PathFinder::ClearAStarPath()
{
    m_vecLastAStarPath.clear();
}

// File writer uses this path when saving
const std::vector<Position>& PathFinder::GetAStarPath() const
{
    return m_vecLastAStarPath;
}

// Check bounds, walls, and diagonal corner cutting
bool PathFinder::CanMoveToNeighbour(const DungeonMap& dungeonMap,
                                    const Position& currentPosition,
                                    const Position& neighbourPosition) const
{
    if (!dungeonMap.IsWalkable(neighbourPosition))
    {
        return false;
    }

    int iRowDirection = neighbourPosition.iRow - currentPosition.iRow;
    int iColumnDirection = neighbourPosition.iColumn - currentPosition.iColumn;

    if (iRowDirection != 0 && iColumnDirection != 0)
    {
        Position verticalPosition(currentPosition.iRow + iRowDirection, currentPosition.iColumn);
        Position horizontalPosition(currentPosition.iRow, currentPosition.iColumn + iColumnDirection);

        // Diagonal moves cannot pass through wall corners
        if (!dungeonMap.IsWalkable(verticalPosition) || !dungeonMap.IsWalkable(horizontalPosition))
        {
            return false;
        }
    }

    return true;
}

// Straight moves cost 1 and diagonal moves cost about 1.41
double PathFinder::GetMovementCost(const Position& currentPosition, const Position& neighbourPosition) const
{
    int iRowDifference = currentPosition.iRow - neighbourPosition.iRow;
    int iColumnDifference = currentPosition.iColumn - neighbourPosition.iColumn;

    return std::sqrt(static_cast<double>((iRowDifference * iRowDifference) + (iColumnDifference * iColumnDifference)));
}

// Count row and column distance for H
double PathFinder::GetManhattanDistance(const Position& firstPosition, const Position& secondPosition) const
{
    return static_cast<double>(std::abs(firstPosition.iRow - secondPosition.iRow) +
                               std::abs(firstPosition.iColumn - secondPosition.iColumn));
}

// Follow parent links from exit back to start
std::vector<Position> PathFinder::BuildPath(const Position& exitPosition,
                                            const PathNode arrPathNodes[DungeonMap::MAP_SIZE][DungeonMap::MAP_SIZE]) const
{
    std::vector<Position> vecPath;
    Position currentPosition = exitPosition;

    // Parent links go backwards, so reverse before returning
    while (currentPosition.IsValid())
    {
        vecPath.push_back(currentPosition);
        currentPosition = arrPathNodes[currentPosition.iRow][currentPosition.iColumn].parentPosition;
    }

    std::reverse(vecPath.begin(), vecPath.end());
    return vecPath;
}

// Show path on a copy so the loaded map stays unchanged
void PathFinder::DisplayPathMap(const DungeonMap& dungeonMap, const std::vector<Position>& vecPath) const
{
    std::vector<std::string> vecPathRows = dungeonMap.GetRows();

    for (const Position& pathPosition : vecPath)
    {
        char& chTile = vecPathRows[pathPosition.iRow][pathPosition.iColumn];

        if (chTile != 's' && chTile != 'x')
        {
            chTile = 'p';
        }
    }

    for (const std::string& strRow : vecPathRows)
    {
        std::cout << strRow << '\n';
    }
}