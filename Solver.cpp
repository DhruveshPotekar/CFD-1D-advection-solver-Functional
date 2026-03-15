#include <vector>
#include <cmath>
#include <fstream>
#include <iostream>
#include <chrono>
#include <iomanip>

// from grid.cpp
extern int nx;
extern double x_start;
extern double x_end;
extern double dx;
extern std::vector<double> x;

// solution fields
std::vector<double> u;
std::vector<double> rhs;

// solver variables
double a;
double cfl;
double final_time;
double time_sim;
double elapsed;

double L1_error;
double RMSE_error;

double initial_center;
double initial_width;


// functions from other files
void generate_grid(int nx_input, double xs, double xe);
void computeUpwindRHS(const std::vector<double>& u,
                      std::vector<double>& rhs,
                      double a);
void explicitEuler(std::vector<double>& u,
                   const std::vector<double>& rhs,
                   double dt);


// initialize solver data
void initialize_solver(int nx_input,
                       double xs,
                       double xe,
                       double a_input,
                       double cfl_input,
                       double final_time_input)
{
    generate_grid(nx_input, xs, xe);

    u.resize(nx, 0.0);
    rhs.resize(nx, 0.0);

    a = a_input;
    cfl = cfl_input;
    final_time = final_time_input;
    time_sim = 0.0;
    elapsed = 0.0;

    L1_error = 0.0;
    RMSE_error = 0.0;

    initial_center = 0.0;
    initial_width = 1.0;
}


// initialize Gaussian
void initializeGaussian(double center, double width)
{
    initial_center = center;
    initial_width = width;

    for (int i = 0; i < nx; ++i)
    {
        u[i] = std::exp(-std::pow((x[i] - center) / width, 2));
    }
}


// time step
double computeTimeStep()
{
    return cfl * dx / std::abs(a);
}


// periodic wrap for exact solution
double wrapToDomain(double xpos)
{
    double length = x_end - x_start;

    while (xpos < x_start)
    {
        xpos += length;
    }

    while (xpos >= x_end)
    {
        xpos -= length;
    }

    return xpos;
}


// exact solution
double exactSolution(double xpos)
{
    double shifted_x = xpos - a * time_sim;
    shifted_x = wrapToDomain(shifted_x);

    return std::exp(-std::pow((shifted_x - initial_center) / initial_width, 2));
}


// L1 error
double computeL1Error()
{
    double sum = 0.0;

    for (int i = 0; i < nx; ++i)
    {
        double u_exact = exactSolution(x[i]);
        double diff = std::abs(u[i] - u_exact);
        sum += diff;
    }

    return sum / nx;
}


// RMSE
double computeRMSE()
{
    double sum = 0.0;

    for (int i = 0; i < nx; ++i)
    {
        double u_exact = exactSolution(x[i]);
        double diff = u[i] - u_exact;
        sum += diff * diff;
    }

    return std::sqrt(sum / nx);
}


// run solver
void runSolver()
{
    auto start = std::chrono::high_resolution_clock::now();

    int step = 0;

    while (time_sim < final_time)
    {
        double dt = computeTimeStep();

        if (time_sim + dt > final_time)
        {
            dt = final_time - time_sim;
        }

        computeUpwindRHS(u, rhs, a);
        explicitEuler(u, rhs, dt);

        time_sim += dt;
        ++step;

        if (step % 50 == 0)
        {
            std::cout << "Step: " << step
                      << ", Time: " << time_sim << std::endl;
        }
    }

    std::cout << "Finished. Total steps = "
              << step
              << ", Final time = "
              << time_sim
              << std::endl;

    L1_error = computeL1Error();
    RMSE_error = computeRMSE();

    auto end = std::chrono::high_resolution_clock::now();
    elapsed = std::chrono::duration<double>(end - start).count();
}


// write numerical solution only
void writeSolution(const char* filename)
{
    std::ofstream file(filename);

    for (int i = 0; i < nx; ++i)
    {
        file << x[i] << " " << u[i] << "\n";
    }

    file.close();
}


// write numerical + exact + error
void writeSolutionWithExact(const char* filename)
{
    std::ofstream file(filename);
    file << std::scientific << std::setprecision(6);

    file << "# Number of cells = " << nx << "\n";
    file << "# CFL = " << cfl << "\n";
    file << "# a = " << a << "\n";
    file << "# L1 error = " << L1_error << "\n";
    file << "# Root mean square error = " << RMSE_error << "\n";
    file << "# Wall time = " << elapsed << " seconds\n";
    file << "\n";

    file << "VARIABLES = \"x\" \"Numerical_solution\" \"Exact_solution\" \"Error\"\n";
    file << "ZONE I=" << nx << ", F=POINT\n";

    for (int i = 0; i < nx; ++i)
    {
        double u_exact = exactSolution(x[i]);
        double error = u[i] - u_exact;

        file << x[i] << " "
             << u[i] << " "
             << u_exact << " "
             << error << "\n";
    }

    file.close();
}