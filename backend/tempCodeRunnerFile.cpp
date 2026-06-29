#include "ida.h"

int weakheuristic(const State& s)
{
    int wrong = 0;
    for(int i = 0; i<54; ++i)
        if(s[i] != solved[i]) wrong++;
    return wrong/8;
}

int heuristic(const CornerCoord& c, const EdgeCoord& e)
{
    return
        CORNER_DB[encode_corner_coord(c)];
}

IDAResult ida_search(const State& s, const CornerCoord& corner, 
    const EdgeCoord& edge, int g, int bound, vector<int>& path,
    int last_move, long long& nodes)
{
    nodes++;
    int f = g + weakheuristic(s);