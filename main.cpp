#include <iostream>

// functions from solver.cpp
void initialize_solver(int nx_input,
                       double xs,
                       double xe,
                       double a_input,
                       double cfl_input,
                       double final_time_input);

void initializeGaussian(double center, double width);
void runSolver();
void writeSolutionWithExact(const char* filename);

int main()
{
    int nx = 1600;
    double x_start = 0.0;
    double x_end = 1.0;
    double a = 1.0;
    double cfl = 0.8;
    double final_time = 1.0;

    initialize_solver(nx, x_start, x_end, a, cfl, final_time);

    initializeGaussian(0.3, 0.08);

    runSolver();

    writeSolutionWithExact("solution_x1600.dat");

    return 0;
}
