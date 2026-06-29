#include "ida.h"

int heuristic(const CornerCoord& c, const EdgeCoord& e)
{
    return max(CORNER_DB[encode_corner_coord(c)],EDGE_DB[encode_edge_coord(e)]);
}

int opposite(int a, int b)
{
    return (a == 0 && b == 1) ||
           (a == 1 && b == 0) ||
           (a == 2 && b == 3) ||
           (a == 3 && b == 2) ||
           (a == 4 && b == 5) ||
           (a == 5 && b == 4);
}


IDAResult ida_search(const State& s, const CornerCoord& corner, 
    const EdgeCoord& edge, int g, int bound, vector<int>& path,
    int last_move, long long& nodes)
{
    nodes++;
    if(is_solved(s)) return {true, 0};
    int min_exceeded = INT_MAX;

    Child children[18];
    int childCount = 0;

    for(int i = 0; i < 18; ++i)
    {
        if(last_move != -1)
        {
            int last = last_move / 3;
            int curr = i / 3;

            if(last == curr)
                continue;

            if(opposite(last, curr) && curr < last)
                continue;
        }

        CornerCoord nextCorner;
        nextCorner.perm = PERM_NEXT[corner.perm][i];
        nextCorner.orient = ORIENT_NEXT[corner.orient][i];

        EdgeCoord nextEdge;
        nextEdge.comb = EDGE_COMB_PERM_NEXT[edge.comb][edge.perm][i].comb;
        nextEdge.perm = EDGE_COMB_PERM_NEXT[edge.comb][edge.perm][i].perm;
        nextEdge.orient = EDGE_ORIENT_NEXT[edge.comb][edge.orient][i];

        int h = heuristic(nextCorner, nextEdge);
        int childF = g + 1 + h;

        // Don't recurse if we already know it'll fail
        if(childF > bound)
        {
            min_exceeded = min(min_exceeded, childF);
            continue;
        }

        int pos = childCount;

        while(pos > 0 && children[pos - 1].f > childF)
        {
            children[pos] = children[pos - 1];
            pos--;
        }

        children[pos] =
        {
            i,
            childF,
            nextCorner,
            nextEdge
        };

        childCount++;
    }

    for(int j = 0; j < childCount; ++j)
    {
        const Child& child = children[j];

        path.push_back(child.move);

        State next = apply_move(s, ALL_MOVES[child.move].move);

        auto [found, exceeded] = ida_search(next, child.corner, child.edge, g + 1, bound, path, child.move, nodes);

        if(found)
            return {true, 0};

        min_exceeded = min(min_exceeded, exceeded);

        path.pop_back();
    }

    return {false, min_exceeded};
}

vector<string> ida_star(const State& start)
{
    if(is_solved(start)) return {};

    CornerState c = extract_corner_state(start);
    CornerCoord startCorner;
    startCorner.perm = encode_corner_perm(c);
    startCorner.orient = encode_corner_orient(c);

    EdgeState e = extract_edge_state(start);
    EdgeCoord startEdge;
    startEdge.comb = encode_edge_combination(e);
    startEdge.perm = encode_edge_perm(e);
    startEdge.orient = encode_edge_orient(e);

    int bound = heuristic(startCorner, startEdge);
    vector<int> path;
    long long nodes = 0;

    while(true)
    {
        cout << "Trying bound: " << bound << "\n";
        path.clear();
        
        auto [found, next_bound] = ida_search(start, startCorner, 
            startEdge, 0, bound, path, -1, nodes);
        if(found)
        {
            vector<string> res;
            for(int idx : path)
                res.push_back(ALL_MOVES[idx].name);
            return res;
        }
        cout << "Nodes expanded: " << nodes << "\n";
        bound = next_bound;
    }
}