#pragma once
#include <ostream>
#include <set>

using namespace std;

template<int N>
struct NQueensNode{
    //To build the solution bottom up
    NQueensNode<N>* parent = 0;
    int queens[N];

    NQueensNode(int queensconfig[N], NQueensNode<N> parent): queens(queensconfig), parent(&parent){}

    bool operator==(const NQueensNode<N> other) const {
        return equal(queens.begin(), queens.end(), other.queens.begin());
    }

    ostream& operator<<(ostream &os)
    {
        os << "[";
        for (int i = 0; i < N; i++) {
            //To get something close to real chess notation
            //i = 0 -> 97 -> a
            //i = 25 -> 122 -> z
            os << " Q" << (char)((i%26)+97) << queens[i] << ";";
        }
        os << " ]" << endl;
        return os;
    }

    //We modify one row at a time, always resetting the row we touched each time so that
    //We only modify one row at a time:
    //a neighbour is a position obtained with just one move
    set<NQueensNode<N>> expand() {
        set<NQueensNode<N>> res;
        int queens_copy[N];
        copy(queens.begin(), queens.end(), queens_copy.begin());
        for (int rows = 0; rows < N; rows++) {
          for (int cols = 0; cols < N; cols++) {
            if (!(cols == queens[rows])) {
               queens_copy[rows] = cols;
               NQueensNode<N> child(queens_copy, this);
               res.insert(child);
            }
          }
          queens_copy[rows] = queens[rows];
        }
        return res;
    }
};


// ==================== FOR TOMORROW ===============================

struct NQueensRepairHeuristic() {
    //Function object that checks how many collisions we currently have in a position
    //Can also be used as goal checker!
}

struct UnitaryCostTraversal() {
    //Simple functor that adds one for each traversal
}

//I would gladly avoid writing this but I need it in order not to cut corners during
//the coding of the AStar algorithm
struct RepairGoal() {
    //Using the repair Heuristic, returns true is no conflict
}
