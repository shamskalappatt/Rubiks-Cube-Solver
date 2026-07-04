#include "cube.h"
#include "corner_db.h"
#include "edge_db.h"

int heuristic(const CornerCoord& c, const EdgeCoord& e1, const EdgeCoord& e2);
int opposite(int a, int b);

struct IDAResult
{
    bool found;
    int next_bound;
};

struct Child
{
    int move;
    int f;
    CornerCoord corner;
    EdgeCoord edge1;
    EdgeCoord edge2;
};

bool solvedCoords(const CornerCoord& corner, const EdgeCoord& edge1, const EdgeCoord& edge2);
IDAResult ida_search(const CornerCoord& corner, const EdgeCoord& edge1, const EdgeCoord& edge2, int g, int bound, vector<int>& path, int last_move, long long& nodes);

vector<string> ida_star(const State& start);