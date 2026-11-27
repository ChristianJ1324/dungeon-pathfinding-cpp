/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Graph.h
Description : Declares the item graph and traversal functions
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include "DungeonMap.h"
#include <array>
#include <string>
#include <vector>

class Graph
{
public:
    static const int NODE_COUNT = DungeonMap::ITEM_COUNT + 1;

    struct GraphNode
    {
        char chLabel;
        Position position;
    };

    // Creates graph nodes and edges from a loaded map
    void BuildFromMap(const DungeonMap& dungeonMap);

    // Tell menu if graph actions can be used or not
    bool IsBuilt() const;

    // Print the edge weights in a matrix
    void DisplayAdjacencyMatrix() const;

    // Print each node with its connected neighbours
    void DisplayAdjacencyList() const;

    // Return item visit order using DFS from s
    std::vector<int> GetDepthFirstTraversalOrder() const;

    // Return item visit order using BFS from s
    std::vector<int> GetBreadthFirstTraversalOrder() const;

    // Prints a traversal result
    void DisplayTraversalOrder(const std::vector<int>& vecTraversalOrder, const std::string& strTraversalName) const;

private:
    struct Edge
    {
        int iToNodeIndex;
        double dWeight;
    };

    // Reset matrix and list before a rebuild
    void Reset();

    // Add one undirected weighted edge
    void AddUndirectedEdge(int iFromNodeIndex, int iToNodeIndex, double dWeight);

    // Keep neighbour order predictable for output and traversal
    void SortEdgesByDistance(std::vector<Edge>& vecEdges, bool bClosestFirst) const;

    // Get the weight between two graph nodes
    double GetDistanceBetweenNodes(int iFirstNodeIndex, int iSecondNodeIndex) const;

    // Counts visited items without counting s
    int CountVisitedItems(const std::array<bool, NODE_COUNT>& arrVisited) const;

    std::array<GraphNode, NODE_COUNT> m_arrNodes;
    std::array<std::array<double, NODE_COUNT>, NODE_COUNT> m_arrAdjacencyMatrix;
    std::array<std::vector<Edge>, NODE_COUNT> m_arrAdjacencyList;
    bool m_bIsBuilt = false;
};