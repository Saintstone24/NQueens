# NQueens
NQueens Problem solved with A-Star and SAT-Reduction. For the Artificial Intelligence Course of MARR (Master Artificial Intelligence and Robotics Rome) of 2025/26

## Why N-Queens? 

Amongst the proposed problems, I picked N-Queens simply because I really like chess. As for why the SAT reduction, this is also simple: I quite like logic as well ;).

## How is this repository going to be structured 

As it would be clear by looking at the commits, I am writing this before any single line of code. This is because I want to test my ability to plan in advance and actually follow a given structure. Moreover, thinking the problem through before starting to write any code is the best approach anyway (see [this nice book](https://mitp-content-server.mit.edu/books/content/sectbyfn/books_pres_0/6515/sicp.zip/index.html)). 

First of all, everything is going to be written in c++, since I want to practice the language while producing efficient code with a language that will not get in the way during metrics profiling. For the A Star implementation, I am planning to use templates. The A Star algorithm instance will be a template of 4 typenames: 

- A `ProblemNode` with the relevant information of that problem node. We will assume that whatever we receive as node, it will have an `expand()` method.
- A `Heuristic` function object that supports a function call of type `obj(dst,src)` with destination and source being the goal and the source. When the goal is implicit we will set `dst` equal to source;
- A `Cost` function object that supports a similar function call as heuristic, but this time for computing the traversal cost (not the total cost, which is handled iteratively by the algorithm);
- A `Goal` function objects that asks for a node and tells us if it's the goal or not. To make it easy to wrap heuristic functions inside the goal function I'm going to model the AStar algorithms as to expect goal functors to ask for dest and source just like the aforementioned heuristic and cost functions.

The algorithm will take an initial node, an heuristic function, a cost function, a goal function and - eventually - a goal node as input. It will then insert the first node in the queue and follow with the algorithm structure that was given as reference, expanding the node - which is the same as executing every action and updating the explored and frontier set/queue accordingly. 

This structure will allow to change up heuristics, cost functions and goals in whatever way as long as they obey the given constraints. 

As for the SAT conversion, I'm thinking about writing a toSAT function that simply writes the problem into a DIMACS format. I have already prepared the CNF formulas for the N queens problem. In paper. 

## Benchmarks

To see how the algorithm performs I've built a recursive Runner that calls itself mutliple times up to a base case that stops the recursion. This is quite heavy notationwise but that's the only reasonable approach I've found while looking online. To take advantage of templates N is to be known at compile time and for this reason it was not possible to build a simple for loop from the lowest number (4) to the highest one (32). I've made two benchmarkers, the first one to test this logic out and the second one adding cross validation. The code is in great part a copy of the first piece of code but I wanted to try since I was not seeing as I wanted a line (in log scale!) increasing as N increased, which is what I expected since N-Queens is NP. The other experiment I did showed this in some way or another.

## SAT 

The N-Queens problem can be reduced to a SAT problem by defining boolean variables `q_ij`, where `q_ij` is true if and only if a queen is placed at column i and row j. What we have then is that for every queen - one variable that is true - then there must not be any queen in the same row nor in the same column or the same diagonal. This is all fully expressed by the following formula:

``` text
\begin{align*}
\bigwedge_{i=1}^{N} \bigwedge_{j=1}^{N} \Bigg( q_{ij} \implies & \left( \bigwedge_{\substack{l=1 \\ l \neq i}}^{N} \neg q_{lj} \right) \wedge \\ 
& \left( \bigwedge_{\substack{m=1 \\ m \neq j}}^{N} \neg q_{im} \right) \wedge \\
& \left( \bigwedge_{(r, t) \in S_{ij}} \neg q_{rt} \right) \Bigg)
\end{align*}
```

Where:
- i, l, r represent column indices.
- j, m, t represent row indices.
- `S_ij` is the set of index pairs such that the absolute value of the difference between row indexes equals the one of column indexes, that is: 

``` text
S_{ij} = \{ (r, t) \mid 1 \le r,t \le N, (r,t) \neq (i,j), |r-i| = |t-j| \}
```

To transform this into CNF, we rely on the following: 

``` text
q_{ij} \to (\text{Constraint}_1 \land \text{Constraint}_2 \dots)\implies \neg q_{ij} \lor (\text{Constraint}_1 \land \text{Constraint}_2 \dots) \implies (\neg q_{ij} \lor \text{Constraint}_1) \land (\neg q_{ij} \lor \text{Constraint}_2) \dots.
```

This results in the almost complete CNF formula:

``` text
\begin{align*}
\bigwedge_{i=1}^{N} \bigwedge_{j=1}^{N} \Bigg( & \left( \bigwedge_{\substack{l=1 \\ l \neq i}}^{N} (\neg q_{ij} \lor \neg q_{lj}) \right) \wedge \\ 
& \left( \bigwedge_{\substack{m=1 \\ m \neq j}}^{N} (\neg q_{ij} \lor \neg q_{im}) \right) \wedge \\
& \left( \bigwedge_{(r, t) \in S_{ij}} (\neg q_{ij} \lor \neg q_{rt}) \right) \Bigg)
\end{align*}
```

To complete it, we need to enforce that at least one queen exists per row (or column). The good thing is that this is already in CNF: 

``` text
\bigwedge_{i=1}^{N} (\bigvee_{j=1}^{N} q_{ij})
```

What I am going to do now is simply write a function that takes N as input and produces a DIMACS file for the N queens problem and find a sat solver that can be called from the program itself to read the file and solve the SAT. The SAT I landed on is *MiniSAT*, which I thought suited the task perfectly. MiniSAT is small and does exactly what I need while providing nothing more - even though the page claims that the solver was actually updated year after year after winning all the industrial categories of the SAT 2005 competition, as also stated on the man page. The man page was more than enough to figure out how the solver is used: 

``` text
    minisat [options] input-file result-output-file
    minisat takes as input a plain or gzipped DIMACS formatted file. The satisfiability of this input problem is indicated both via standard output and the return value.
```

## Running the code

To run the code, clone the repository, then from the root directory enter the docker directory and run the dedicated script.

``` sh
cd docker
chmod u+x runcontainer.bash
./runcontainer.bash
```

The bash script is just made of two silly commands to create the docker, copy the data from the `src` subdirectory and launch a tmux session inside the container. From the container one can compile whatever he wishes too and even test it with valgrind. If the file structure remains the same, these are two simple commands to build the code to test AStar and to test SAT.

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
# For a complete testing 
```

I decided against adding octave to the visualize the plots since I did not want the container to be too heavy. If one wishes to visualize them, it is easy enough to tinker with the dockerfile or to either use the local machine directly. Personally, I have built everything over ubuntu noble: simply make sure to have a c++ compiling toolchain along with octave; to see the plots, use `octave --persist yourfile.m`. 

Moreover, I also decided not to create a big test file with both AStar and SAT. This is more a style choice than anything else, as it would have been a matter of copying one main into the other. In fact, since the two solutions are fundamentally different and use completely different code, I did not want to mix them into a single bundle. 
