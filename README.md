# Rubik's Cube Optimal Solver

This is an optimal rubik's cube solver implemented in C++ using Iterative Deepening A* (IDA*) algorithm using corner and edge Pattern Databases (PDBs) based on the algorithm developed by Richard Korf. The solver guarantees the shortest possible solution to the scrambled cube while using memory efficient coordinate respresentation and pre-computed tranistion tables for faster search. The user can configure any valid scrambled cube via a 3D interactive web interface and simply hit solve to get the solution.

## Features:
- Optimal Rubik's Cube solver using IDA*
- Corner and edge Pattern Database heuristics
- Memory-efficient coordinate representation
- Precomputed transition tables
- Move pruning
- Move ordering
- Interactive 3D web interface

## Algorithm:
The algorithm used is IDA*. Here each state of the cube has an h value derived from a heurestic function that estimates the number of moves it takes to reach the solution from that state. This is combined with the depth of the state to get the f value. The seach algorithm does not explore states that have an f value beyond its current bound. Once all the possible states have been explored, the algorithm chooses the minimum f value that exceeded the bound as the new bound and the search repeats. This is why it is known as "Iterative Deepening" each iteration we increase max depth of the algortihm. This repeats until the solution is found.

f(n) = g(n) + h(n) (where g is the depth of the state)

IDA* performs a series of depth-first searches with increasing cost bounds. Because the heuristic is admissible, the first solution found is guaranteed to be optimal. This is unlike regular DFS where you would usually have find the minimum of all possible solutions.

![IDA* in trees](images/image.png)

To reduce the branching factor redundant moves are eliminated:
Consecutive turns of the same face are skipped.
Opposite face repitions are also skipped.
This process is known as pruning.

Another optimization that we implimented is move ordering wherein we order the recursive function call putting those successive states that have lesser f value first. This means the search algrithm searches the more promising branches first instead of going in an arbitiary pre determined order.

### Heurestic function:
The heurestic function: the heurestic function that we use here uses pattern databases or PDB, specifically the corner database for all 8 corners and 2 edge databases one for the first 6 edges and the other for the remaining 6. For every state the heurestic takes the maximum value from all the PDB's.

![Heurestic function used](images/image-1.png)

### Pattern Database:
When thinking about deriving a good heurestic function you may think of contructing a precomputed lookup table that tells us the mimimun moves required to reach the solved state for all states of the cube. However since there are a staggering 43 quintillion states in a 3x3x3 rubik's cube, we cannot store the number of moves it takes to solve each and every state of the cube. That would take an impractically large ammount of space. Although if this were possible we would have a perfect heurestic: one that tells us exactly how many moves are needed to reach the solution for every state.

But there is a comprimise: the Pattern Databases (PDBs) which tell us the the minimum number of moves to solve a subset of the cube while ignoring the other pieces. This takes significantly lesser space since the same configuration of a subset of the cube repeats in many many states of the cube. The corner DB for example has only 264 million entries, which takes only megabytes of space. However there is the tradeoff of accuracy, solving just the corners may take 8 moves but the whole cube may take 6 additional moves. Hence on its own, one pattern database is not sufficient as a heurestic.

This is why we use multiple PDBs, 3 in this case. Taking the max value of all of these gives us our best estimate: our heurestic.

The PDBs are initialized via breadth-first search (BFS) which gives the minimum number of moves for a solved cube to reach every subset state. This conversely gives us the minimum number of moves for every state to reach solved state.

![BFS to construct the corner database](images/image-2.png)

### Coordinate System:
We also needed a better way to keep track of the cube state. Keeping an array of 54 stickers at all times to know the state proved to be inefficient since to calculate the heurestic we only needed subsets of the cube and hence a lot of the information is not even used. This is also the case while constructing the databases. To resolve this we only keep track in the form of subset coordinates. Coordinates tell us exactly which state each subset is in using few numbers for corners we require the permutation number and the orientation number, for edges we required the combination number as well.

![Corner Coordinate Implementation](images/image-3.png)

The coordinate numbers are derived from an actual subset state using encode function, so each coordinate maps to a unique subset state. We can retreive the subset state from a coordinate using complimentary decode functions. For example the corner permutations are encoded using Lehmer Code and decoded using its inverse.

![Lehmer Code for Corner Permutation Number](images/image-4.png)

### Transition Tables:
However replacing the array representation of the state also meant we needed a new way to know the next state after a particular move. This was acheived using precomputed lookup tables that would tell us the next coordinate after every move for a each coordinate. Theese are relatively small and saves us a significant ammount of time by replacing the apply move function. These are known as transition tables. They are extremely cheap and can just be intialized when the server is booted up. 

Hence we can effectively search and build databases without needing to use the full 54 member array for each function call.

![Construction of Corner Permutation Transition Table](images/image-5.png)


## Installation

### Prerequisites

Make sure the following are installed:

- Git
- C++17 compatible compiler (GCC/Clang/MSVC)
- Node.js (v18 or later)
- npm

### Clone the repository

```bash
git https://github.com/shamskalappatt/Rubiks-Cube-Solver
cd Rubiks-Cube-Solver
```

### Backend

Navigate to the backend directory.

```bash
cd backend
```

Compile the solver.

```bash
cmake -B build
cmake --build build
```

### Frontend

Open another terminal.

```bash
cd frontend
npm install
npm run dev
```

### Running the application

1. Start the backend server.
2. Start the frontend.
3. Open the displayed localhost URL in your browser.
4. Configure the 3D cube to a valid state and hit **Solve**.

![Frontend](images/image6.png)
### Disclaimers:

1. Valid Cube States
The application assumes that the cube configuration entered by the user is valid and physically reachable. Invalid cube states are not detected and may result in undefined behaviour.

2. Performance
This solver guarantees optimal solutions, but optimal search becomes computationally expensive for deeply scrambled cubes. The current implementation uses an 8-corner Pattern Database together with two disjoint 6-edge Pattern Databases. While these heuristics perform well for lightly and moderately scrambled cubes, they become less informative for deeper positions, causing the search time to increase significantly.

Improving performance on deep scrambles typically requires substantially larger Pattern Databases or alternative search strategies, both of which involve trade-offs in memory usage, preprocessing time, or optimality.
