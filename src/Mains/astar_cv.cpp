#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>
#include <random>
#include "../NQueens/nqueens.hpp"
#include "../AStar/astar.hpp"

using namespace std;

const int NUM_RUNS = 10; // Number of random instances per N

// Struct to store statistical results
struct ExperimentResult {
    int N;
    double time_mean;
    double time_std;
    double nodes_mean;
    double nodes_std;
    double mem_mean;
    double mem_std;
};

std::vector<ExperimentResult> results;

template<int N>
struct Runner {
    static void run() {

        // Vectors to collect raw data for this N
        std::vector<double> times;
        std::vector<double> nodes;
        std::vector<double> memory;

        // Random Number Generator for Start States
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, N - 1);

        int successful_runs = 0;

        for (int r = 0; r < NUM_RUNS; ++r) {
            // Generate Random Start State
            int initial_queens[N];
            for (int i = 0; i < N; ++i) {
                initial_queens[i] = dis(gen);
            }

            NQueensNode<N> startNode(initial_queens);
            NQueensNode<N> goalNode = startNode;

            NQueensRepairHeuristic<N> heuristic;
            UnitaryCostTraversal<NQueensNode<N>> cost;
            RepairGoal<N> goalCheck;

            AStar<NQueensNode<N>,
                  NQueensRepairHeuristic<N>,
                  UnitaryCostTraversal<NQueensNode<N>>,
                  RepairGoal<N>> solver(startNode, goalNode, heuristic, cost, goalCheck);

            auto start_t = std::chrono::high_resolution_clock::now();
            const auto* result = solver.search();
            auto end_t = std::chrono::high_resolution_clock::now();

            std::chrono::duration<double, std::milli> elapsed = end_t - start_t;

            if (result) {
                times.push_back(elapsed.count());
                nodes.push_back((double)solver.nodes_expanded);
                memory.push_back((double)solver.max_frontier_size);
                successful_runs++;
            }
        }

        if (successful_runs > 0) {

            // lambda to compute mean and std
            auto compute_stats = [](const std::vector<double>& v) {
                double sum = std::accumulate(v.begin(), v.end(), 0.0);
                double mean = sum / v.size();
                double sq_sum = std::inner_product(v.begin(), v.end(), v.begin(), 0.0);
                double stdev = std::sqrt(sq_sum / v.size() - mean * mean);
                return std::make_pair(mean, stdev);
            };

            auto t_stats = compute_stats(times);
            auto n_stats = compute_stats(nodes);
            auto m_stats = compute_stats(memory);

            results.push_back({
                N,
                t_stats.first, t_stats.second,
                n_stats.first, n_stats.second,
                m_stats.first, m_stats.second
            });

            std::cerr << "Finished N=" << N << " (" << successful_runs << "/" << NUM_RUNS
                      << " runs) | Time: " << t_stats.first << "ms (+/- " << t_stats.second << ")" << std::endl;
        } else {
            std::cerr << "Failed N=" << N << std::endl;
        }

        Runner<N + 1>::run();
    }
};

template<>
struct Runner<33> {
    static void run() {}
};

int main() {
    std::cerr << "Starting Benchmark (N=4 to 32, " << NUM_RUNS << " runs each)..." << std::endl;
    Runner<4>::run();

    std::cout << "% N-Queens A* Benchmark (Mean + StdDev)" << std::endl;
    std::cout << "clear; close all; clc;" << std::endl << std::endl;

    //Print the vector based on a lambda that extracts the relevant portion of the struct
    auto print_vec = [](string name, auto func) {
        std::cout << name << " = [";
        for (size_t i = 0; i < results.size(); ++i)
            //Determine whether to close with a comma or not if we are at the end
            std::cout << func(results[i]) << (i < results.size()-1 ? ", " : "");
        std::cout << "];" << std::endl;
    };

    //For each vector there's a lambda that just extracts the right vector from the struct
    //Which is cleaner than having a big for loop with all the vectors one after the others
    print_vec("N", [](const ExperimentResult& r){ return r.N; });
    print_vec("Time_Mean", [](const ExperimentResult& r){ return r.time_mean; });
    print_vec("Time_Std", [](const ExperimentResult& r){ return r.time_std; });
    print_vec("Nodes_Mean", [](const ExperimentResult& r){ return r.nodes_mean; });
    print_vec("Nodes_Std", [](const ExperimentResult& r){ return r.nodes_std; });
    print_vec("Mem_Mean", [](const ExperimentResult& r){ return r.mem_mean; });
    print_vec("Mem_Std", [](const ExperimentResult& r){ return r.mem_std; });

    std::cout << std::endl << "% --- SHADED PLOT FUNCTION ---" << std::endl;
    std::cout << "function plot_shaded(x, y, err, color_code, title_text, y_label)" << std::endl;
    std::cout << "    curve1 = y + err;" << std::endl;
    std::cout << "    curve2 = max(y - err, 0.1);" << std::endl; // Avoid negative log
    std::cout << "    x2 = [x, fliplr(x)];" << std::endl;
    std::cout << "    inBetween = [curve1, fliplr(curve2)];" << std::endl;
    std::cout << "    fill(x2, inBetween, color_code, 'FaceAlpha', 0.2, 'EdgeColor', 'none');" << std::endl;
    std::cout << "    hold on;" << std::endl;
    std::cout << "    semilogy(x, y, 'Color', color_code, 'LineWidth', 2, 'Marker', 'o');" << std::endl;
    std::cout << "    title(title_text);" << std::endl;
    std::cout << "    xlabel('N (Board Size)');" << std::endl;
    std::cout << "    ylabel(y_label);" << std::endl;
    std::cout << "    grid on;" << std::endl;
    std::cout << "    hold off;" << std::endl;
    std::cout << "endfunction" << std::endl << std::endl;

    std::cout << "figure('Name', 'N-Queens Performance', 'NumberTitle', 'off');" << std::endl;

    std::cout << "subplot(3, 1, 1);" << std::endl;
    std::cout << "plot_shaded(N, Time_Mean, Time_Std, 'b', 'Execution Time (ms)', 'Time (ms)');" << std::endl;

    std::cout << "subplot(3, 1, 2);" << std::endl;
    std::cout << "plot_shaded(N, Nodes_Mean, Nodes_Std, 'r', 'Nodes Expanded', 'Count');" << std::endl;

    std::cout << "subplot(3, 1, 3);" << std::endl;
    std::cout << "plot_shaded(N, Mem_Mean, Mem_Std, 'g', 'Max Frontier Size', 'Node Count');" << std::endl;

    std::cerr << "Done!" << std::endl;
    return 0;
}
