#include "cube.h"
#include "corner_db.h"
#include "edge_db.h"

int heuristic(const CornerCoord& c, const EdgeCoord& e);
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
    EdgeCoord edge;
};

IDAResult ida_search(const State& s, const CornerCoord& corner, const EdgeCoord& edge, int g, int bound, vector<int>& path,
    int last_move, long long& nodes);

vector<string> ida_star(const State& start);