Pathfinding Dungeon Map

Overview

This project is a console based dungeon pathfinding program built using C++.
It loads 20x20 map files, builds an item graph for DFS and BFS traversal, and uses A* to find a path from the start to the exit.

Features

- Load and validate dungeon map text files
- Pick maps from the ExampleMaps folder using arrow key navigation
- Display the loaded map
- Display the generated item graph as an adjacency matrix or adjacency list
- Run DFS and BFS from the start square
- Run A* pathfinding from s to x
- Save A* paths as text map files using p path squares

Challenges Faced

- Keeping graph traversal separate from A* pathfinding
- Handling disconnected item graphs without inventing extra edges
- Preventing diagonal A* movement from cutting through wall corners
- Keeping saved paths readable by preserving s and x

Improvements & Extensions

- Coloured console output for walls, items, start, exit, and path squares
- Timing information for DFS, BFS, and A* so performance can be compared
- Save DFS and BFS traversal orders to separate text files
- Map checking mode that lists all validation issues found in one pass

Author

Christian Jamieson
christian.jamieson@mds.ac.nz
