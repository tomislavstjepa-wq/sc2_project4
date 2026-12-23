#include <iostream>
#include <vector>
#include <random>
#include <fstream>

int main()
{



int L = 50;
int N = 1000; 
int steps = 1000;
double pc = 0.4;
double pr = 0.01;

std::vector<int> x(N);
std::vector<int> y(N);
std::vector<int> status(N);

std::mt19937_64 generator(42);
std::uniform_int_distribution<int> position(0, L-1);

for (int i = 0; i < N; i++ )
{
x[i] = position(generator);
y[i] = position(generator);
status[i] = 1;
}


for (int i = 0; i < 5; i++)
{
status[i] = 2;
}




std::uniform_int_distribution<int> direction(0, 4);
std::uniform_real_distribution<double> probaility(0.0, 1.0);

std::ofstream file("visual_results.txt");
std::ofstream positions("positions.txt");
std::cout << "Time\tHealthy\tSick\tImmune\n";
std::cout << 0 << "\t" << N-5 << "\t" << 5 << "\t" << 0 << "\n";
file << "Time\tHealthy\tSick\tImmune\n";
file << 0 << "\t" << N-5 << "\t" << 5 << "\t" << 0 << "\n";
positions << "Time\tID\tX\tY\tStatus\n";

for (int i = 0; i < N; i++)
{
positions << 0 << "\t"
          << i << "\t"
          << x[i] << "\t"
          << y[i] << "\t"
          << status[i] << "\n";
}







for (int t = 0; t < steps; t++)
{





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

x[i] = (x[i] + L) % L;
y[i] = (y[i] + L) % L;

}





std::vector<int> nstatus = status;

for (int i = 0; i < N; i++)
{
if (status[i] == 1)
{
for (int j = 0; j < N; j++)
{
if (status[j] == 2 && x[i] == x[j] && y[i] == y[j]) 
{
if (probaility(generator) < pc)
{
nstatus[i] = 2;    
}    
break;
}   
}
}
}

status = nstatus;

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








int h = 0;
int s = 0;
int im = 0;

for (int i = 0; i < N; i++)
{ 
if (status[i] == 1)
{
h++;    
}
else if (status[i] == 2)
{
s++;    
}
else if (status[i] == 3)
{
im++;
}
}



std::cout << t+1 << "\t"
          << h << "\t"
          << s << "\t"
          << im << "\n";

file << t+1 << "\t"
     << h << "\t"
     << s << "\t"
     << im << "\n";

for (int i = 0; i < N; i++)
{
positions << t+1 << "\t"
          << i << "\t"
          << x[i] << "\t"
          << y[i] << "\t"
          << status[i] << "\n";
}



}
file.close();
positions.close();
return 0;
}