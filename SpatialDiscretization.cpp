#include <vector>

// uses grid variables from grid.cpp
extern int nx;
extern double dx;

// periodic index function
int periodicIndex(int i, int nx);

// upwind RHS computation
void computeUpwindRHS(const std::vector<double>& u,
                      std::vector<double>& rhs,
                      double a)
{
    for (int i = 0; i < nx; ++i)
    {
        int im1 = periodicIndex(i - 1, nx);
        int ip1 = periodicIndex(i + 1, nx);

        if (a > 0.0)
        {
            rhs[i] = -a * (u[i] - u[im1]) / dx;
        }
        else
        {
            rhs[i] = -a * (u[ip1] - u[i]) / dx;
        }
    }
}