PROJECT ----> Simple Epidemic Simulator:

RUNNING THE SIMULATOR:

Please, before running the simulator, compile the program as instructed in README.txt file in the src folder.

Open terminal inside the run folder and execute:

.\epidemic.exe

INPUT PARAMETERS:

The following simulation parameters are read from the input.txt file. The parameters must be given in the following order:

1) L ---> Size of the square grid (Must be positive)
2) N ---> Total random walkers population (Must be positive)
3) Number of simulation time steps
4) pc ---> Probability of infection (0.0 - 1.0)
5) pr ---> Probability of recovery (0.0 - 1.0)
6) Number of initially sick individuals (Cannot exceed the population)
7) Number of initially vaccinated individuals (Cannot exceed the population)
8) Random number generator seed

DEFAULT INPUT PARAMETERS:

50
1000
1000
0.4
0.01
5
0
42

The parameters can be directly modified in input.txt without recompiling the program.

OUTPUT FILES:

1)visual_results.txt ---> Contains 4 columns (Time, Healthy, Sick, Immune)

This file records/tracks the number of individuals in each health state at every time step, including the initial configuration.

2)positions.txt ---> Contains 5 columns (Time, ID, X, Y, Status)

This file records/tracks the position and health status of each individual at every time step.
The health statuses are represented by the following integers:

1 = Healthy
2 = Sick
3 = Immune

Both files created by the simulator, can be used for plotting and spatial visualization of the epidemic.
The output files are overwritten when a new simulation is run, hence previous results should be saved separately if needed for comparison. Please note, visual_results.txt and positions.txt already exist as an example from of the simulator for the default input parameters.





