# Advanced Graph Algorithms Lab

## Core concepts
This assignment focuses on directed graphs, traversal methods, and strongly connected components.

### Required methods
Students should implement:
- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- inDegree
- outDegree
- bfs
- dfs
- hasPath
- shortestPath
- stronglyConnectedComponents
- isStronglyConnected

## Analysis questions
I built a directed graph class in C++ using an adjacency map (each vertex maps to its neighbors and edge weights). 
BFS vs. DFS: BFS uses a queue and visits vertices level by level. DFS uses a stack and goes as deep as possible before backing up. BFS is better for fewest-step paths.
Why SCCs are useful: An SCC is a group of vertices that can all reach each other. In a dependency graph, a large SCC means a circular dependency. In a social network, it shows a tight group.
Adjacency maps: Using unordered_map makes checking, adding, and removing edges about `O(1)` on average. inDegree and removeVertex are slower because they check every vertex.
Complexity. BFS, DFS, and SCC (Kosaraju's algorithm) are all `O(V + E)`. Mine is slightly slower in practice because neighbors() sorts its results.
Shortest path vs. reachability. hasPath only says yes or no. shortestPath returns the actual route. Mine uses BFS, so it counts edges, not weights.
Writing Prompt

## Writing prompt
A directed graph is better when relationships only go one way, like following someone online, web links, or course prerequisites. SCCs reveal tightly connected regions where everything can reach everything else. If you treat each SCC as one node, the rest of the graph has no cycles, which shows how the groups connect.

