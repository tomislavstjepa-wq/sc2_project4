#include <iostream>
#include <vector>
#include <random>
#include <fstream>
#include "simulation.h"

int main()
{

//here we have simulation parameters
//where L grid size and N population
//and pc is the infection probability while pr is recovery one

int L;
int N; 
int steps;
double pc;
double pr;
int initial_sick;
int vaccinated;
int seed;

//now we need to input file and allow to read the simulation parameters

std::ifstream input("input.txt");

//error message in case input.txt invalid

if (!input)
{
std::cout << "Could not open input.txt\n";
return 1;
}

if(!(input >> L >> N >> steps >> pc >> pr >> initial_sick >> vaccinated >> seed))
{
std::cout << "Invalid input file\n";
return 1;
}
input.close();


//check if inputs parameters are actually valid

if(L <= 0 || N <= 0 || steps < 0 || pc < 0 || pc > 1 || pr < 0 || pr > 1 || initial_sick < 0 || vaccinated < 0 || initial_sick > N || vaccinated > N - initial_sick)
{
std::cout << "Invalid simulation parameters\n";
return 1;
}


//here position and health status for each walker in vector storing form
//where 1 is health, 2 is sick, and 3 is immune

std::vector<int> x(N);
std::vector<int> y(N);
std::vector<int> status(N);


//random numer generator with a fixed seed while using same seed allowing us to reproduce our results

std::mt19937_64 generator(seed);

//distribution for generating random initial positions

std::uniform_int_distribution<int> position(0, L-1);

//here we initialize each walker at random position, where all healthy

for (int i = 0; i < N; i++ )
{
x[i] = position(generator);
y[i] = position(generator);
status[i] = 1;
}

//next, we set the first 5 individuals as sick, so we can introduce the sickness to population

for (int i = 0; i < initial_sick; i++)
{
status[i] = 2;
}
for (int i = initial_sick; i < initial_sick + vaccinated; i++)
{
status[i] = 3;
}


//then here we need random movement distribution, infection and recovery
//direction 0 equal to same position, and 1 to 4 the four possible movements up,down,right and left


std::uniform_int_distribution<int> direction(0, 4);
std::uniform_real_distribution<double> probaility(0.0, 1.0);

//this part to create outputs files for counting population and positions of walkers
//these files are essential for us in order to proceed with the visualization of the program

std::ofstream file("visual_results.txt");
std::ofstream positions("positions.txt");

//next we write the column headings and initial population counts at t equal 0

int initial_healthy = N - initial_sick - vaccinated; 

std::cout << "Time\tHealthy\tSick\tImmune\n";
std::cout << 0 << "\t" << initial_healthy << "\t" << initial_sick << "\t" << vaccinated << "\n";
file << "Time\tHealthy\tSick\tImmune\n";
file << 0 << "\t" << initial_healthy << "\t" << initial_sick << "\t" << vaccinated << "\n";
positions << "Time\tID\tX\tY\tStatus\n";

//save the initial position and health status for every walker loop

for (int i = 0; i < N; i++)
{
positions << 0 << "\t"
          << i << "\t"
          << x[i] << "\t"
          << y[i] << "\t"
          << status[i] << "\n";
}



//this is our main simulation loop
//where at each time step, we move walkers and spread the disease,
//recover sick individuals and also save the results



for (int t = 0; t < steps; t++)
{


//calling the movement function to move all walkers 

move_walkers(N, L, x, y, generator, direction);



//spread the disease using the infection function

infect(N, pc, x, y, status, generator, probaility);


//calling recovery function to recover some sick individuals

recover(N, pr, status, generator, probaility);






//here we reset the population counters for the current time step


int healthy = 0;
int sick = 0;
int immune = 0;


//calling the counting of the individuals in each health state function

count_status(N, status, healthy, sick, immune);



//display the population counts in the terminal

std::cout << t+1 << "\t"
          << healthy << "\t"
          << sick << "\t"
          << immune << "\n";

//then save population counts for the current time step          

file << t+1 << "\t"
     << healthy << "\t"
     << sick << "\t"
     << immune << "\n";


//save the position and health status for each walker loop.
//for spatial visualization of epidemic     

for (int i = 0; i < N; i++)
{
positions << t+1 << "\t"
          << i << "\t"
          << x[i] << "\t"
          << y[i] << "\t"
          << status[i] << "\n";
}



}
//close the output files after simulation is done and close program
file.close();
positions.close();
return 0;
}