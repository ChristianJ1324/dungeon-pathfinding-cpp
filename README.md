# Dungeon Pathfinding (A*, BFS & DFS)

A C++ console-based dungeon pathfinding and graph-traversal program that loads 20×20 map files, constructs an item graph for **DFS** and **BFS**, and uses **A\*** to compute optimal paths from start (`s`) to exit (`x`).

## Features
- **Map Loader & Validator:** Validates 20×20 dungeon map text files in one pass and reports any formatting issues.
- **Interactive Map Picker:** Browse maps in `ExampleMaps/` using arrow-key navigation.
- **Graph Representation:** Generates an item graph and displays it as an **adjacency matrix** or **adjacency list**.
- **Search & Pathfinding:**
  - **DFS & BFS** traversal from the start square (with traversal order export).
  - **A\*** pathfinding from `s` to `x` with corner-cutting prevention around walls.
  - **Performance Timing:** Compares execution times across DFS, BFS, and A\*.
- **Coloured Console Output & Export:** Highlights walls, items, start, exit, and computed `p` path squares, and saves solved maps to text files.

## Building & Running
Open `PathfindingAssignment.sln` in **Visual Studio** (C++ / MSVC) and build & run (`F5` or `Ctrl+F5`).
