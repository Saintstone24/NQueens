#include <iostream>
#include <vector>
#include "../NQueens/nqueens.hpp"
#include "../AStar/astar.hpp"

using namespace std;

int main() {
    const int N = 16;

    cout << "=== N-Queens Solver (A* + Min-Conflicts Heuristic) ===" << endl;

    // Setup Initial State
    int initial_queens[N] = {0};

    NQueensNode<N> startNode(initial_queens);

    // Create a dummy goal node.
    int goal_queens[N] = {0};
    NQueensNode<N> goalNode(goal_queens);

    cout << "Problem Size (N): " << N << endl;
    cout << "Start State: " << startNode << endl;

    // Functors
    NQueensRepairHeuristic<N> heuristic;
    UnitaryCostTraversal<NQueensNode<N>> cost;
    RepairGoal<N> goalCheck;

    // Initialize A*
    AStar<NQueensNode<N>,
          NQueensRepairHeuristic<N>,
          UnitaryCostTraversal<NQueensNode<N>>,
          RepairGoal<N>> solver(startNode, goalNode, heuristic, cost, goalCheck);

    // Run Search
    cout << "Starting search..." << endl;
    const auto* result = solver.search();

    // Output Results
    if (result) {
        cout << "\n Solution Found!" << endl;
        cout << "-----------------" << endl;
        cout << "Nodes Expanded:    " << solver.nodes_expanded << endl;
        cout << "Max Frontier Size: " << solver.max_frontier_size << endl;
        cout << "Path Cost (g):     " << result->g << endl;
        cout << "Final State:       " << result->node << endl;

        // Reconstruct Path by following parents
        // The 'parent' pointer is now part of the AStarNode structure
        vector<const AStarNode<NQueensNode<N>>*> path;
        const auto* curr = result;
        while (curr != nullptr) {
            path.push_back(curr);
            curr = curr->parent;
        }

        cout << "\nSolution Path (Start -> Goal):" << endl;
        int step = 0;
        // Iterate backwards from start to goal (since we collected goal->start)
        for (auto it = path.rbegin(); it != path.rend(); ++it) {
            const auto* stepNode = *it;
            cout << "Step " << step++ << ": "
                 << stepNode->node
                 << " (f=" << stepNode->f
                 << ", g=" << stepNode->g
                 << ", h=" << stepNode->f - stepNode->g << ")" << endl;
        }

    } else {
        cout << "\n No solution found." << endl;
        cout << "Nodes Expanded: " << solver.nodes_expanded << endl;
    }

    return 0;
}
