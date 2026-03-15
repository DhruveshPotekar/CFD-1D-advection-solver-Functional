#include <vector>

// grid variables
int nx;
double x_start;
double x_end;
double dx;
std::vector<double> x;


// grid generation
void generate_grid(int nx_input, double xs, double xe)
{
    nx = nx_input;
    x_start = xs;
    x_end = xe;

    dx = (x_end - x_start) / nx;

    x.resize(nx);

    for (int i = 0; i < nx; ++i)
    {
        x[i] = x_start + i * dx;
    }
}


// access functions
int getNx()
{
    return nx;
}

double getDx()
{
    return dx;
}

double getX(int i)
{
    return x[i];
}

const std::vector<double>& getXCoords()
{
    return x;
}