#include <iostream>
#include <fstream>
#include <string>

/**
 * See Readme and Report for in depth comment
 * * Variables:
 * q_{i,j} (Queen at COLUMN i, ROW j) is mapped to variable index: (i * N) + j + 1 (vector indexing of a matrix, starting from 1)
 * where i, j are 0-indexed internally (0 to N-1).
 * * Constraints:
 * 1. Completeness: At least one queen per column.
 * 2. Conflicts: No two queens share a row, column, or diagonal.
 */
void generateNQueensDIMACS(int N, const std::string& filename) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing." << std::endl;
        return;
    }

    // Just some stats
    // We need them to write the header
    int numVars = N * N;
    long numClauses = 0;

    // Constraint 1: At least one queen per column (N clauses)
    numClauses += N;

    //For each row or column there's N choose 2 ways of picking a conflict
    auto nCr2 = [](long n) { return n * (n - 1) / 2; };

    //Scanning the board, we have one big diagonal of lenght N, two of lenght N-1, two of lenght N-2... up to two of lenght 1, which do not actually matter
    //Same goes for shifted diagonals or antidiagonals - -45 degrees. For each of the diagonals we have k choose 2 conflicts where k is the diagonal lenght
    //Then total conflicts is 2 times (N choose 2 (big diagonal) plus the sum of k from 2 to N-1 of k choose 2). From the hockey-stick identity the sum becomes
    //simply N choose 3.
    //See https://en.wikipedia.org/wiki/Hockey-stick_identity
    auto nCr3 = [](long n) { return n * (n - 1) * (n - 2) / 6; };

    long rowColClauses = 2 * N * nCr2(N);

    //Divided to show the mathematics more clearly
    long diagClausesOneDir = nCr2(N) + 2 * nCr3(N);
    long diagClausesTotal = 2 * diagClausesOneDir;

    numClauses += rowColClauses + diagClausesTotal;

    std::cout << "Number of conflict clauses is: " << numClauses-N << std::endl;
    //Header
    out << "p cnf " << numVars << " " << numClauses << "\n";

    //At least a queen per column
    for (int c = 0; c < N; ++c) {
        for (int r = 0; r < N; ++r) {
            // Variable index corresponding to (col=c, row=r)
            int varIdx = (c * N) + r + 1;
            out << varIdx << " ";
        }
        out << "0\n";
    }

    //Conflicts
    //Both i and j scan the whole array so they are not really row and column but more like the actual variables q_ij
    //The modulo math is needed to regain the columns and the rows
    for (int i = 0; i < numVars; ++i) {
        for (int j = i + 1; j < numVars; ++j) {
            int c1 = i / N;
            int r1 = i % N;
            int c2 = j / N;
            int r2 = j % N;

            if (c1 == c2 || r1 == r2 || std::abs(c1 - c2) == std::abs(r1 - r2)) {
                // DIMACS clause: -Var1 -Var2 0
                out << "-" << (i + 1) << " -" << (j + 1) << " 0\n";
            }
        }
    }

    out.close();
    std::cout << "Generated DIMACS file: " << filename << " (N=" << N << ", Clauses=" << numClauses << ")" << std::endl;
}
