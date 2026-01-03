#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <sstream>
#include <string>
#include "satwriter.hpp"
#include "satreader.hpp"

using namespace std;

struct SATResult {
    int N;
    double time_ms;
    int vars;
    int clauses;
};

// Function to parse the DIMACS file and extract Vars/Clauses
std::pair<int, int> getDimacsStats(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) return {0, 0};

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == 'c') continue;
        if (line[0] == 'p') {
            std::stringstream ss(line);
            std::string temp;
            int vars, clauses;
            //Just getting what I need since i didn't provide a way to access it
            //from the writer since that is a function now. I could make it a
            //functor but I am not doing that
            ss >> temp >> temp >> vars >> clauses;
            return {vars, clauses};
        }
    }
    return {0, 0};
}

int main() {
    const int MIN_N = 4;
    const int MAX_N = 32;

    std::vector<SATResult> results;

    std::ofstream out("results_sat.m");
    if (!out.is_open()) {
        std::cerr << "Error: Could not create results_sat.m" << std::endl;
        return 1;
    }

    std::cerr << "Starting SAT Benchmark (N=" << MIN_N << " to " << MAX_N << ")..." << std::endl;

    for (int N = MIN_N; N <= MAX_N; ++N) {
        std::string filename = "nqueens_" + std::to_string(N) + ".cnf";

        generateNQueensDIMACS(N, filename);

        auto stats = getDimacsStats(filename);

        // prevent board printout in terminal
        std::streambuf* original_cout = std::cout.rdbuf();
        std::stringstream capture_buffer;
        std::cout.rdbuf(capture_buffer.rdbuf());

        auto start_time = std::chrono::high_resolution_clock::now();

        solveAndPrintSAT(N, filename, "minisat");

        auto end_time = std::chrono::high_resolution_clock::now();

        // Restore cout
        std::cout.rdbuf(original_cout);

        std::chrono::duration<double, std::milli> elapsed = end_time - start_time;

        results.push_back({N, elapsed.count(), stats.first, stats.second});

        std::cerr << "Finished N=" << N
                  << " | Vars: " << stats.first
                  << " | Clauses: " << stats.second
                  << " | Time: " << elapsed.count() << "ms" << std::endl;
    }

    //Octave script
    //This time to file since I handled files all night long
    out << "% N-Queens SAT Benchmark Results" << std::endl;
    out << "clear; close all; clc;" << std::endl << std::endl;

    //The same print vec we had for the AStar benchmarker (i like lambdas)
    auto print_vec = [&](string name, auto func) {
        out << name << " = [";
        for (size_t i = 0; i < results.size(); ++i)
            out << func(results[i]) << (i < results.size()-1 ? ", " : "");
        out << "];" << std::endl;
    };

    print_vec("N", [](const SATResult& r){ return r.N; });
    print_vec("Time_ms", [](const SATResult& r){ return r.time_ms; });
    print_vec("Vars", [](const SATResult& r){ return r.vars; });
    print_vec("Clauses", [](const SATResult& r){ return r.clauses; });

    out << std::endl;
    out << "figure('Name', 'N-Queens SAT Performance', 'NumberTitle', 'off');" << std::endl;

    out << "subplot(3, 1, 1);" << std::endl;
    out << "semilogy(N, Time_ms, '-o', 'LineWidth', 2, 'MarkerFaceColor', 'b');" << std::endl;
    out << "title('SAT Execution Time vs N (Log Scale)');" << std::endl;
    out << "xlabel('N (Board Size)');" << std::endl;
    out << "ylabel('Time (ms)');" << std::endl;
    out << "grid on;" << std::endl;

    out << "subplot(3, 1, 2);" << std::endl;
    out << "semilogy(N, Clauses, '-s', 'LineWidth', 2, 'MarkerFaceColor', 'r');" << std::endl;
    out << "title('Complexity (Number of Clauses) vs N (Log Scale)');" << std::endl;
    out << "xlabel('N (Board Size)');" << std::endl;
    out << "ylabel('Count');" << std::endl;
    out << "grid on;" << std::endl;

    out << "subplot(3, 1, 3);" << std::endl;
    out << "semilogy(N, Vars, '-^', 'LineWidth', 2, 'MarkerFaceColor', 'g');" << std::endl;
    out << "title('Model Size (Number of Variables) vs N (Log Scale)');" << std::endl;
    out << "xlabel('N (Board Size)');" << std::endl;
    out << "ylabel('Count');" << std::endl;
    out << "grid on;" << std::endl;

    out.close();
    std::cerr << "done... :D" << std::endl;

    return 0;
}
