/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Graph.cpp
Description : Builds and traverses the item graph
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Graph.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <queue>
#include <stack>

const double NO_EDGE = 0.0;

// Build graph from s and the items only
void Graph::BuildFromMap(const DungeonMap& dungeonMap)
{
    Reset();

    // Leave graph empty if there is no loaded map yet
    if (!dungeonMap.IsLoaded())
    {
        return;
    }

    m_arrNodes[0] = { 's', dungeonMap.GetStartPosition() };

    // Node zero is s then the items go in letter order
    const std::array<Position, DungeonMap::ITEM_COUNT>& arrItemPositions = dungeonMap.GetItemPositions();

    for (int iItemIndex = 0; iItemIndex < DungeonMap::ITEM_COUNT; ++iItemIndex)
    {
        m_arrNodes[iItemIndex + 1] = { static_cast<char>('a' + iItemIndex), arrItemPositions[iItemIndex] };
    }

    // each node picks its own two closest neighbours
    for (int iNodeIndex = 0; iNodeIndex < NODE_COUNT; ++iNodeIndex)
    {
        std::vector<Edge> vecNearestEdges;

        for (int iOtherNodeIndex = 0; iOtherNodeIndex < NODE_COUNT; ++iOtherNodeIndex)
        {
            // skip itself so the distance list only has real neighbours
            if (iNodeIndex == iOtherNodeIndex)
            {
                continue;
            }

            vecNearestEdges.push_back({ iOtherNodeIndex, GetDistanceBetweenNodes(iNodeIndex, iOtherNodeIndex) });
        }

        // closest two are at the front after sorting
        SortEdgesByDistance(vecNearestEdges, true);

        for (int iNearestIndex = 0; iNearestIndex < 2 && iNearestIndex < static_cast<int>(vecNearestEdges.size()); ++iNearestIndex)
        {
            AddUndirectedEdge(iNodeIndex, vecNearestEdges[iNearestIndex].iToNodeIndex, vecNearestEdges[iNearestIndex].dWeight);
        }
    }

    m_bIsBuilt = true;
}

// quick check so we dont print empty graph
bool Graph::IsBuilt() const
{
    return m_bIsBuilt;
}

// show weights in matrix view
void Graph::DisplayAdjacencyMatrix() const
{
    if (!m_bIsBuilt)
    {
        std::cout << "Load a valid map before displaying the adjacency matrix.\n";
        return;
    }

    std::cout << "Adjacency matrix\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "     ";

    for (const GraphNode& node : m_arrNodes)
    {
        std::cout << std::setw(7) << node.chLabel;
    }

    std::cout << '\n';

    for (int iRow = 0; iRow < NODE_COUNT; ++iRow)
    {
        std::cout << std::setw(3) << m_arrNodes[iRow].chLabel << "  ";

        for (int iColumn = 0; iColumn < NODE_COUNT; ++iColumn)
        {
            if (m_arrAdjacencyMatrix[iRow][iColumn] == NO_EDGE)
            {
                // missing edges
                std::cout << std::setw(7) << "-";
            }
            else
            {
                std::cout << std::setw(7) << m_arrAdjacencyMatrix[iRow][iColumn];
            }
        }

        std::cout << '\n';
    }
}

// Show each node with its stored neighbours
void Graph::DisplayAdjacencyList() const
{
    if (!m_bIsBuilt)
    {
        std::cout << "Load a valid map before displaying the adjacency list.\n";
        return;
    }

    std::cout << "Adjacency list\n";
    std::cout << std::fixed << std::setprecision(2);

    for (int iNodeIndex = 0; iNodeIndex < NODE_COUNT; ++iNodeIndex)
    {
        std::cout << m_arrNodes[iNodeIndex].chLabel << ": ";

        for (std::size_t iEdgeIndex = 0; iEdgeIndex < m_arrAdjacencyList[iNodeIndex].size(); ++iEdgeIndex)
        {
            const Edge& edge = m_arrAdjacencyList[iNodeIndex][iEdgeIndex];

            if (iEdgeIndex > 0)
            {
                std::cout << ", ";
            }

            std::cout << m_arrNodes[edge.iToNodeIndex].chLabel << " (" << edge.dWeight << ")";
        }

        std::cout << '\n';
    }
}

// Build DFS order starting from s
std::vector<int> Graph::GetDepthFirstTraversalOrder() const
{
    std::vector<int> vecTraversalOrder;

    if (!m_bIsBuilt)
    {
        return vecTraversalOrder;
    }

    std::array<bool, NODE_COUNT> arrVisited;
    arrVisited.fill(false);

    std::stack<int> stackNodeIndexes;
    stackNodeIndexes.push(0);
    int iVisitedItemCount = 0;

    // DFS follows one branch before backing up
    while (!stackNodeIndexes.empty() && iVisitedItemCount < DungeonMap::ITEM_COUNT)
    {
        int iCurrentNodeIndex = stackNodeIndexes.top();
        stackNodeIndexes.pop();

        if (arrVisited[iCurrentNodeIndex])
        {
            continue;
        }

        arrVisited[iCurrentNodeIndex] = true;
        vecTraversalOrder.push_back(iCurrentNodeIndex);

        if (iCurrentNodeIndex > 0)
        {
            ++iVisitedItemCount;
        }

        // Push furthest first so closest comes off the stack first
        std::vector<Edge> vecEdges = m_arrAdjacencyList[iCurrentNodeIndex];
        SortEdgesByDistance(vecEdges, false);

        for (const Edge& edge : vecEdges)
        {
            if (!arrVisited[edge.iToNodeIndex])
            {
                stackNodeIndexes.push(edge.iToNodeIndex);
            }
        }
    }

    return vecTraversalOrder;
}

// Build BFS order starting from s
std::vector<int> Graph::GetBreadthFirstTraversalOrder() const
{
    std::vector<int> vecTraversalOrder;

    if (!m_bIsBuilt)
    {
        return vecTraversalOrder;
    }

    std::array<bool, NODE_COUNT> arrVisited;
    arrVisited.fill(false);

    std::queue<int> queueNodeIndexes;
    queueNodeIndexes.push(0);
    arrVisited[0] = true;
    int iVisitedItemCount = 0;

    // BFS spreads out from s level by level
    while (!queueNodeIndexes.empty() && iVisitedItemCount < DungeonMap::ITEM_COUNT)
    {
        int iCurrentNodeIndex = queueNodeIndexes.front();
        queueNodeIndexes.pop();
        vecTraversalOrder.push_back(iCurrentNodeIndex);

        if (iCurrentNodeIndex > 0)
        {
            ++iVisitedItemCount;
        }

        std::vector<Edge> vecEdges = m_arrAdjacencyList[iCurrentNodeIndex];
        SortEdgesByDistance(vecEdges, true);

        for (const Edge& edge : vecEdges)
        {
            if (!arrVisited[edge.iToNodeIndex])
            {
                // mark so we dont add the same node to queue multiple times
                arrVisited[edge.iToNodeIndex] = true;
                queueNodeIndexes.push(edge.iToNodeIndex);
            }
        }
    }

    return vecTraversalOrder;
}

// printing traversal indexes as letters
void Graph::DisplayTraversalOrder(const std::vector<int>& vecTraversalOrder, const std::string& strTraversalName) const
{
    if (!m_bIsBuilt)
    {
        std::cout << "Load a valid map before running " << strTraversalName << ".\n";
        return;
    }

    if (vecTraversalOrder.empty())
    {
        std::cout << strTraversalName << " did not visit any nodes.\n";
        return;
    }

    std::cout << strTraversalName << " order: ";

    for (std::size_t iIndex = 0; iIndex < vecTraversalOrder.size(); ++iIndex)
    {
        if (iIndex > 0)
        {
            std::cout << " -> ";
        }

        std::cout << m_arrNodes[vecTraversalOrder[iIndex]].chLabel;
    }

    std::cout << '\n';

    std::array<bool, NODE_COUNT> arrVisited;
    arrVisited.fill(false);

    // Rebuild visited flags so we can print missing items
    for (int iNodeIndex : vecTraversalOrder)
    {
        arrVisited[iNodeIndex] = true;
    }

    int iVisitedItemCount = CountVisitedItems(arrVisited);

    if (iVisitedItemCount < DungeonMap::ITEM_COUNT)
    {
        // split nearest neighbour ties by label
        std::cout << strTraversalName << " could not reach all items because the generated graph is disconnected.\n";
        std::cout << "Unreached items: ";

        bool bHasPrintedItem = false;

        for (int iNodeIndex = 1; iNodeIndex < NODE_COUNT; ++iNodeIndex)
        {
            if (!arrVisited[iNodeIndex])
            {
                if (bHasPrintedItem)
                {
                    std::cout << ", ";
                }

                std::cout << m_arrNodes[iNodeIndex].chLabel;
                bHasPrintedItem = true;
            }
        }

        std::cout << '\n';
    }
}

// Reset old graph data before we load a new map
void Graph::Reset()
{
    for (std::array<double, NODE_COUNT>& arrRow : m_arrAdjacencyMatrix)
    {
        arrRow.fill(NO_EDGE);
    }

    for (std::vector<Edge>& vecEdges : m_arrAdjacencyList)
    {
        vecEdges.clear();
    }

    m_bIsBuilt = false;
}

// Store an undirected edge in the matrix and list
void Graph::AddUndirectedEdge(int iFromNodeIndex, int iToNodeIndex, double dWeight)
{
    // if the reverse edge already exists dont add twice
    if (m_arrAdjacencyMatrix[iFromNodeIndex][iToNodeIndex] != NO_EDGE)
    {
        return;
    }

    m_arrAdjacencyMatrix[iFromNodeIndex][iToNodeIndex] = dWeight;
    m_arrAdjacencyMatrix[iToNodeIndex][iFromNodeIndex] = dWeight;

    m_arrAdjacencyList[iFromNodeIndex].push_back({ iToNodeIndex, dWeight });
    m_arrAdjacencyList[iToNodeIndex].push_back({ iFromNodeIndex, dWeight });

    // Output and traversal stay in the same order
    for (std::vector<Edge>* pVecEdges : { &m_arrAdjacencyList[iFromNodeIndex], &m_arrAdjacencyList[iToNodeIndex] })
    {
        SortEdgesByDistance(*pVecEdges, true);
    }
}

// Sort closest first, or backwards for stack based DFS
void Graph::SortEdgesByDistance(std::vector<Edge>& vecEdges, bool bClosestFirst) const
{
    std::sort(vecEdges.begin(), vecEdges.end(),
        [this, bClosestFirst](const Edge& firstEdge, const Edge& secondEdge)
        {
            if (firstEdge.dWeight == secondEdge.dWeight)
            {
                // Labels break ties so the order stays consistent
                if (bClosestFirst)
                {
                    return m_arrNodes[firstEdge.iToNodeIndex].chLabel < m_arrNodes[secondEdge.iToNodeIndex].chLabel;
                }

                return m_arrNodes[firstEdge.iToNodeIndex].chLabel > m_arrNodes[secondEdge.iToNodeIndex].chLabel;
            }

            if (bClosestFirst)
            {
                return firstEdge.dWeight < secondEdge.dWeight;
            }

            return firstEdge.dWeight > secondEdge.dWeight;
        });
}

// Graph edge weight is straight line distance between nodes
double Graph::GetDistanceBetweenNodes(int iFirstNodeIndex, int iSecondNodeIndex) const
{
    int iRowDifference = m_arrNodes[iFirstNodeIndex].position.iRow - m_arrNodes[iSecondNodeIndex].position.iRow;
    int iColumnDifference = m_arrNodes[iFirstNodeIndex].position.iColumn - m_arrNodes[iSecondNodeIndex].position.iColumn;

    return std::sqrt(static_cast<double>((iRowDifference * iRowDifference) + (iColumnDifference * iColumnDifference)));
}

// count items only since s is not collected
int Graph::CountVisitedItems(const std::array<bool, NODE_COUNT>& arrVisited) const
{
    int iVisitedItemCount = 0;

    for (int iNodeIndex = 1; iNodeIndex < NODE_COUNT; ++iNodeIndex)
    {
        if (arrVisited[iNodeIndex])
        {
            ++iVisitedItemCount;
        }
    }

    return iVisitedItemCount;
}