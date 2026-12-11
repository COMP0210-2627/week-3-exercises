#include <iostream>
#include <array>
#include <vector>
#include <string> 
#include <cmath>
#include <fstream>
#include <stdexcept>
#include "timer.hpp"
#include "planet.hpp"

using vec2 = Planet::vec2;

void write_snapshots(std::vector<vec2> snapshots, std::string filename)
{
    // Open the file and check for filesystem error
    std::fstream fileout;
    fileout.open(filename, std::fstream::out);
    if(!fileout)
    {
        throw std::runtime_error("File " + filename + " failed to open.");
    }

    // Loop over snapshot data and stream it to the file 
    for(auto &v : snapshots)
    {
        fileout << v[0] << " " << v[1] << "\n";
    }

    // good practice to close files when you're done
    // (will automatically close when fileout goes out of scope)
    fileout.close();
}

int main(int argc, char* argv[])
{
    if(argc != 2)
    {
        return -1; // return failure!
    }

    std::size_t steps = std::stol(argv[1]);


    vec2 pos_star = {0,0};
    Planet planet({20000,0}, {0, 50});

    float mass_star = 100000000.0;

    float dt = 0.00001;

    Timer timer;

    std::vector<vec2> snapshots;

    timer.reset(); // start the timer
    for(std::size_t i = 0; i < steps; i++)
    {
        planet.update(pos_star, mass_star, dt);

        // only print out every 10,000 positions to avoid excessively large data capture
       if(i%10000 == 0) snapshots.push_back(planet.get_pos());
    }
    double t = timer.elapsed(); // get the elapsed time in seconds
    std::cout << "Time to run simulation  = " << t << std::endl;

    write_snapshots(snapshots, "output.txt");

    return 0; // return success!
}