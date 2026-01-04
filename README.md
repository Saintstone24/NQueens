# NQueens

NQueens Problem solved with A-Star and SAT-Reduction. For the Artificial Intelligence Course of MARR (Master Artificial Intelligence and Robotics Rome) of 2025/26.

## Why N-Queens?

Amongst the proposed problems, I picked N-Queens simply because I really like chess. As for why the SAT reduction, this is also simple: I quite like logic as well ;).

## File Structure

``` text
.
├── diagrams/          # Plots and UML diagrams 
├── docker/            # Dockerfile and scripts to run the environment
├── report/            # The detailed PDF report and LaTeX source
├── src/               # Source code
│   ├── AStar/         # A* algorithm template implementation
│   ├── AStarTests/    # Benchmarks and tests for A*
│   ├── NQueens/       # NQueens problem formulation
│   └── SAT/           # SAT reduction logic and benchmarks
└── README.md          # This exact file ;)
```

## SAT

First of all, everything is going to be written in C++, since I want to practice the language while producing efficient code that will not get in the way during metrics profiling. For the A-Star implementation, I am planning to use templates. The algorithm instance will be a template of 4 `typenames`:

- A `ProblemNode` with the relevant information of that problem node. We will assume that whatever we receive as a node, it will have an expand() method.

- A `Heuristic` function object that supports a function call of type `obj(dst,src)` with destination and source being the goal and the source. When the goal is implicit we should have `dst=src`.

- A Cost function object that supports a similar function call as heuristic, but this time for computing the traversal cost.

- A Goal function object that asks for a node and a goal and tells us if we reached it (this redundant structure is useful for modularity).

The algorithm will take an initial node, an heuristic function, a cost function, a goal function, and — eventually — a goal node as input. It will then insert the first node in the queue and follow the standard algorithm structure, expanding the node and updating the explored and frontier set/queue accordingly.

This structure allows changing up heuristics, cost functions, and goals in whatever way, as long as they obey the given constraints.

### Benchmarks

To see how the algorithm performs, I've built a recursive Runner that calls itself multiple times up to a base case that stops the recursion. This is quite heavy notation-wise, but that's the only reasonable approach I've found while looking online. To take advantage of templates, N needs to be known at compile time, and for this reason, it was not possible to build a simple for loop from the lowest number (4) to the highest one (32).

I've made two benchmarkers: the first one to test this logic out, and the second one adding something resembling cross-validation. The code is in great part a copy of the first piece of code, but I wanted to try it since I was not seeing the line increasing as N increased (in log scale!) as I wanted, which is what I expected since N-Queens is NP. The other experiment I did showed this in some way or another.

## SAT

The N-Queens problem can be reduced to a SAT problem by defining boolean variables `q_ij`, where q_ij is true if and only if a queen is placed at column i and row j.

For an in-depth discussion of the formulas, the complete CNF derivation, and the specific calculations, please refer to the full report located at report/main.pdf.

As for the implementation, I wrote a "toSAT" function that simply writes the problem into a DIMACS format based on the constraints derived in the report. I then found a SAT solver that can be called from the program itself to read the file and solve the SAT. The solver I landed on is MiniSAT, which I thought suited the task perfectly. MiniSAT is small and does exactly what I need while providing nothing more—even though the page claims that the solver was actually updated year after year after winning all the industrial categories of the SAT 2005 competition. The man page was more than enough to figure out how the solver is used:

``` text
minisat [options] input-file result-output-file
```

## Running the code

To run the code, clone the repository, then from the root directory enter the docker directory and run the dedicated script.

``` sh
cd docker
chmod u+x runcontainer.bash
./runcontainer.bash
```

The bash script is just made of two silly commands to create the docker, copy the data from the src subdirectory, and launch a tmux session inside the container. From the container, one can compile whatever they wish and even test the code with valgrind. 

To compile and run everything, follow this commands:

``` sh
# From the AStarTests folder
# Small test
g++ -g -Wall main.cpp -o main
./main

# Big test
g++ -g -Wall benchmark-astar.cpp -o benchmark-astar 
./benchmark-astar 
# Normally, ./benchmark-astar > results.m creates an octave compatible plot

# From the SAT folder
# Small test
g++ -g -Wall maintester.cpp -o maintester
./maintester

# Big test
g++ -g -Wall benchmark1.cpp -o benchmark1
./benchmark1 
# This also creates many .cnf files and a result.m file among other things.
```

I decided against adding Octave to visualize the plots since I did not want the container to be too heavy. If one wishes to visualize them, it is easy enough to tinker with the dockerfile (just add `octave` to the initial install next to valgrind and the others) or to use their local machine directly. Personally, I have built everything over Ubuntu Noble: simply make sure to have a C++ compiling toolchain along with Octave; to see the plots, use `octave --persist yourfile.m`.

Moreover, I also decided not to create a big test file with both AStar and SAT. This is more a style choice than anything else, as it would have been a matter of copying one main into the other. In fact, since the two solutions are fundamentally different and use completely different code, I did not want to mix them into a single bundle.
