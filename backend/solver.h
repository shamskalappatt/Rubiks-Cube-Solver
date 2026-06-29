#pragma once

#include "cube.h"
#include "corner_db.h"
#include "edge_db.h"
#include "ida.h"

void initializeSolver();
vector<string> solveCube(const State& cube);