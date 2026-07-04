#include "solver.h"

void initializeSolver()
{
    init_corner_lookup();
    init_corner_orient_trans();
    init_edge_lookup();
    build_corner_moves();
    build_perm_table();
    build_orient_table();
    build_comb_table();
    build_edge_moves();
    build_edge_comb_perm_table();
    build_edge_orient_table();

    init_corner_db();
    init_edge_db1();
    init_edge_db2();
}

vector<string> solveCube(const State& cube)
{
    return ida_star(cube);
}