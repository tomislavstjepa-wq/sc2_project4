#pragma once
#include <vector>
#include <random>

//movement function
void move_walkers(int N, int L, 
    std::vector<int>& x,
    std::vector<int>& y,
    std::mt19937_64& generator,
    std::uniform_int_distribution<int>& direction);


//infection function

void infect(int N, double pc, 
    std::vector<int>& x,
    std::vector<int>& y,
    std::vector<int>& status,
    std::mt19937_64& generator,
    std::uniform_real_distribution<double>& probaility);


//recovery function
void recover(int N, double pr, 
    std::vector<int>& status,
    std::mt19937_64& generator,
    std::uniform_real_distribution<double>& probaility);


//population counting function
void count_status(int N,  
    std::vector<int>& status,
    int& healthy,
    int& sick,
    int& immune);


