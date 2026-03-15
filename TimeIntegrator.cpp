#include <vector>

// explicit Euler time integration
void explicitEuler(std::vector<double>& u,
                   const std::vector<double>& rhs,
                   double dt)
{
    int n = u.size();

    for (int i = 0; i < n; ++i)
    {
        u[i] += dt * rhs[i];
    }
}