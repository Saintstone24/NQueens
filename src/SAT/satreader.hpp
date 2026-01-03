#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib> // For system()

/**
 * Runs the SAT solver and interprets the results.
 * The solver used is MiniSAT
 * http://minisat.se/MiniSat.html
 * I choose it because it is small, does what I need and nothing more.
 * Plus, is MIT licensed.
 * Too make the code extensible as required in the homework assignment,
 * I made the solver command a variable.
 */
void solveAndPrintSAT(int N, const std::string& dimacsFile, const std::string& solverCommand = "minisat") {
    std::string outputFile = "solution.txt";

    std::string command = solverCommand + " " + dimacsFile + " " + outputFile + " > /dev/null";
    std::cout << "Running solver: " << command << " ..." << std::endl;
    std::system(command.c_str());

    // Read the output
    std::ifstream in(outputFile);
    if (!in.is_open()) {
        std::cerr << "Error: Could not open solver output file." << std::endl;
        return;
    }

    std::string line;
    std::string status;
    if (std::getline(in, line)) {
        status = line; // First line is either SAT or UNSAT
    }

    if (status != "SAT") {
        std::cout << "Result: " << status << " (No solution found)" << std::endl;
        return;
    }

    std::cout << "Result: SATISFIABLE" << std::endl;

    //Decode variables
    std::vector<int> queens(N, -1); // queens[col] = row

    int var;
    while (in >> var) {
        if (var == 0) break; // End of solution stream

        if (var > 0) { // Positive literal means TRUE (Queen exists here)
            //Back to zero indexing
            int zeroIdx = var - 1;
            int col = zeroIdx / N;
            int row = zeroIdx % N;

            if (col < N) {
                queens[col] = row;
            }
        }
    }

    // Print in Chess Notation
    // Just like NQueens code for AStar
    std::cout << "[";
    for (int i = 0; i < N; i++) {
        // i is the column index
        if (queens[i] != -1) {
            // queens[i] is the row index (0-based)
            char colChar = (char)((i % 26) + 97);
            std::cout << " Q" << colChar << (queens[i] + 1) << ";";
        } else {
            // Should never happen but we want to debug
            std::cout << " Q" << (char)((i % 26) + 97) << "?;";
        }
    }
    std::cout << " ]" << std::endl;

    in.close();
}
