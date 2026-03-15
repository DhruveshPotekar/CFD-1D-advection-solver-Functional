#include <vector>

// field container
std::vector<double> field;


// create field
void create_field(int size)
{
    field.resize(size, 0.0);
}


// access element
double& get_value(int i)
{
    return field[i];
}


// read element
double get_value_const(int i)
{
    return field[i];
}


// field size
int field_size()
{
    return field.size();
}


// direct access to data
std::vector<double>& field_data()
{
    return field;
}