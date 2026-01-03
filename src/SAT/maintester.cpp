// In your main or a test file
#include "satreader.hpp"
#include "satwriter.hpp"

int main() {
  int N = 32;
  std::string filename = "nqueens_" + std::to_string(N) + ".cnf";

  // 1. Generate
  generateNQueensDIMACS(N, filename);

  // 2. Solve & Print
  solveAndPrintSAT(N, filename, "minisat");
}
