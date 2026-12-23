#include "simulation.h"


void move_walkers(int N, int L, 
    std::vector<int>& x,
    std::vector<int>& y,
    std::mt19937_64& generator,
    std::uniform_int_distribution<int>& direction)
{
//this loop move each walker independently in random direction
//all five possible movements(including no movement) have equal probability

for (int i = 0; i < N; i++)
{
int move = direction(generator);
if (move == 1)
{
x[i]++;    
}
else if (move == 2)
{
x[i]--; 
}
else if (move == 3)
{
y[i]++;
}
else if (move == 4)
{
y[i]--; 
}

//this part is for periodic boundary conditions
//walkers leaving basically one side must return from opposite side

x[i] = (x[i] + L) % L;
y[i] = (y[i] + L) % L;

}
}


//infection function

void infect(int N, double pc, 
    std::vector<int>& x,
    std::vector<int>& y,
    std::vector<int>& status,
    std::mt19937_64& generator,
    std::uniform_real_distribution<double>& probaility)


{

//to create a copy of the current health statuses
//this help us prevent newly infected individuals from infecting 
//other walkers during the same infection stage

std::vector<int> newstatus = status;

//this loop is to check wheter a healthy walker shares same position
//with at least one sick walker

for (int i = 0; i < N; i++)
{
if (status[i] == 1)
{
for (int j = 0; j < N; j++)
{
if (status[j] == 2 && x[i] == x[j] && y[i] == y[j]) 
//a healthy walker will become sick with probability equal to pc
{
if (probaility(generator) < pc)
{
newstatus[i] = 2;    
}    
//only one infection attempt is made per healthy walker when a sick walker is found at same place
break;
}   
}
}
}



//next we apply all infection status change

status = newstatus;

}


//recovery function
void recover(int N, double pr, 
    std::vector<int>& status,
    std::mt19937_64& generator,
    std::uniform_real_distribution<double>& probaility)
{

//each sick individual has also a probability equal to pr of recovering
//so recovered individuals become immune after, so thus the loop here

for (int i = 0; i < N; i++)
{
if (status[i] == 2)
{
if (probaility(generator) < pr) 
{
status[i] = 3;    
}   
}   
}



}


//population counting function
void count_status(int N,  
    std::vector<int>& status,
    int& healthy,
    int& sick,
    int& immune)

{


//count the number of indiciduals in each state with this loop

for (int i = 0; i < N; i++)
{ 
if (status[i] == 1)
{
healthy++;    
}
else if (status[i] == 2)
{
sick++;    
}
else if (status[i] == 3)
{
immune++;
}
}


}