#pragma once
#include <queue>
#include <set>
#include <vector>

template <typename ProblemNode>
// Adds search context to the state
struct AStarNode {
    ProblemNode node;
    const AStarNode<ProblemNode>* parent; // Points to an AStarNode inside 'explored'
    int f;
    int g;

    AStarNode(ProblemNode node, const AStarNode<ProblemNode>* parent, int f, int g)
        : node(node), parent(parent), f(f), g(g) {}
};

// Ordering for the priority queue
template <typename ProblemNode>
struct AStarNodePriorityComp {
    using Node = AStarNode<ProblemNode>;
    bool operator()(const Node& a, const Node& b) const {
        return a.f > b.f;
    }
};

// State comparator ensures set uniqueness to be determined by the node only!
template <typename ProblemNode>
struct AStarNodeStateComp {
    using Node = AStarNode<ProblemNode>;
    bool operator()(const Node& a, const Node& b) const {
        return a.node < b.node;
    }
};

template <typename ProblemNode, typename Heuristic, typename Cost, typename GoalF>
struct AStar {
    using Anode = AStarNode<ProblemNode>;
    using PriorityComp = AStarNodePriorityComp<ProblemNode>;
    using StateComp = AStarNodeStateComp<ProblemNode>;

    ProblemNode startNode;
    ProblemNode goalNode;
    Heuristic heurFunction;
    Cost costFunction;
    GoalF goalFunction;

    std::set<Anode, StateComp> explored;

    // Frontier stores copies of nodes that point to parents inside 'explored'
    std::priority_queue<Anode, std::vector<Anode>, PriorityComp> frontier;

    unsigned long nodes_expanded = 0;
    unsigned long max_frontier_size = 0;

    AStar(ProblemNode startnode, ProblemNode goalnode, Heuristic h, Cost c, GoalF g)
        : startNode(startnode), goalNode(goalnode),
          heurFunction(h), costFunction(c), goalFunction(g) {}

    // Returns pointer to the GOAL SEARCH NODE which allows walking up to parent
    const Anode* search() {
        explored.clear();
        frontier = std::priority_queue<Anode, std::vector<Anode>, PriorityComp>();
        nodes_expanded = 0;
        max_frontier_size = 0;

        int start_h = heurFunction(&goalNode, &startNode);

        // Push start node (Parent is nullptr)
        // f = g + h = h since at the start the running cost is zero
        frontier.push(Anode(startNode, nullptr, start_h, 0));

        while (!frontier.empty()) {
            if (frontier.size() > max_frontier_size) max_frontier_size = frontier.size();

            Anode current = frontier.top();
            frontier.pop();

            // Duplicate Check
            if (explored.find(current) != explored.end()) {
                continue;
            }

            // Insert into Explored
            // 'it' is the iterator to the search node in memory
            auto it = explored.insert(current).first;
            // I call it stable since it wont be deleted from memory and I need to ensure parents do not disappear.
            const Anode* stable_current = &(*it);

            // Goal Check
            if (goalFunction(&goalNode, &(stable_current->node))) {
                return stable_current;
            }

            nodes_expanded++;

            // Expand
            std::set<ProblemNode> neighbors = stable_current->node.expand();

            for (const ProblemNode& childState : neighbors) {
                //Child Search
                int step_cost = costFunction(&childState, &stable_current->node);
                int g_child = current.g + step_cost;
                int h_child = heurFunction(&goalNode, &childState);
                int f_child = g_child + h_child;

                //Since the priority queue is ordered by f = g + h we do not need to delete
                //Old nodes with worse fs since the better ones will simply be extracted first.
                //Afterwards the old ones will be discarded since that node was already explored.
                frontier.push(Anode(childState, stable_current, f_child, g_child));
            }
        }

        return nullptr;
    }
};
