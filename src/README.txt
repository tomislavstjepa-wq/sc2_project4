PROJECT ----> Simple Epidemic Simulator:

SOURCE FILES:

main.cpp ---> This file contains the following:

1)Reading input parameters
2)Initialization of the population
3)Main simulation loop of the program
4)Output files generator

simulation.cpp ---> This file contains the following:

1)Functions responsible for random movement
2)Periodic boundary conditions
3)Recovery and population counting

simulation.h ---> This file contains the following:

1)Declarations of the functions that are used in the simulation


COMPILATION:

The program is written in C++ and was tested using GCC compiler or known as (g++) on Windows through MSYS2
and Visual Studio Code.

To successfully compile the program, please open terminal inside the src folder and execute:

g++ main.cpp simulation.cpp -O2 -o ../run/epidemic.exe

The compiled executable will be created inside the run folder.
Additionally, the following program uses standard C++ libraries, so further additional external libraries
are bit required.

After compilation, please follow the instructions in the README.txt file located inside the run folder.

