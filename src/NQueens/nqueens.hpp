#pragma once
#include <cstdlib>
#include <cstring>
#include <ostream>
#include <set>

using namespace std;

template<int N>
struct NQueensNode{
    //Vector of queens, one per column
    //i is the ith COLUMN, queens[i] is the value of the ROW for that column
    int queens[N];

    NQueensNode(int queensconfig[N]){
        std::memcpy(queens, queensconfig, N*sizeof(int));
    }


    bool operator==(const NQueensNode<N> other) const {
        return std::memcmp(queens, other.queens, N*sizeof(int)) == 0;
    }

    friend ostream& operator<<(ostream &os, const NQueensNode<N>& node)
    {
        os << "[";
        for (int i = 0; i < N; i++) {
            // To get something close to real chess notation
            // i = 0 -> 97 -> a
            // i = 25 -> 122 -> z
            os << " Q" << (char)((i%26)+97) << node.queens[i]+1 << ";";
        }
        os << " ]"; // Removed endl to allow chaining in main.cpp
        return os;
    }

    //For the set returned by the expand.
    bool operator<(const NQueensNode<N>& other) const {
        for (int i = 0; i < N; i++) {
            if (queens[i] < other.queens[i]) return true;
            if (queens[i] > other.queens[i]) return false;
        }
        return false; // They are equal
    }

    //We modify one row at a time, always resetting the row we touched each time so that
    //We only modify one row at a time:
    //a neighbour is a position obtained with just one move
    set<NQueensNode<N>> expand() const {
        set<NQueensNode<N>> res;
        int queens_copy[N];
        std::memcpy(queens_copy, queens, N*sizeof(int));
        for (int cols = 0; cols < N; cols++) {
          for (int rows = 0; rows < N; rows++) {
            //If this row is not the one of the current configuration,
            //Create a new position by changing the row of column cols
            //with rows
            if (!(rows == queens[cols])) {
               queens_copy[cols] = rows;
               NQueensNode<N> child(queens_copy);
               res.insert(child);
            }
          }
          //Copy the current row back into cols once we finish iterating on that column
          //Since we want to change one queen at a time (only one action from a position!)
          queens_copy[cols] = queens[cols];
        }
        return res;
    }
};


// ==================== FOR TOMORROW ===============================

template<int N>
struct NQueensRepairHeuristic{

  int operator()(const NQueensNode<N>* goal, const NQueensNode<N>* source) {
      int conflicts = 0;
      auto queens = source->queens;
      for (int col = 0; col < N; col++) {
        int row = queens[col];
        for (int j = 0; j < N; j++) {
          //Skip the current column
          if (j == col)
            continue;
          int i = queens[j];
          //If another column has the same row theres a conflict
          if (i == row)
            conflicts++;
          //If the queen of column j is on the same diagonal of the one at (row, col)
          //Count a conflict
          if(std::abs(col-j) == std::abs(row-i))
            conflicts++;
        }
      }
      //We count each conflict twice so we return half of them
      return conflicts/2;
  }
};

template<typename NodeType>
struct UnitaryCostTraversal{
  int operator()(const NodeType* next, const NodeType* current) {
      return 1;
  }
};

//Since the heuristic is properly defined we can just check whenever the number of conflicts are zero
template<int N>
struct RepairGoal{
    NQueensRepairHeuristic<N> heur;
    int operator()(const NQueensNode<N>* goal, const NQueensNode<N>* source) {
        return heur(goal, source) == 0;
    }
};
