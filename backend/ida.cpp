#include "ida.h"

int heuristic(const CornerCoord& c, const EdgeCoord& e1, const EdgeCoord& e2)
{
    return max(
        CORNER_DB[encode_corner_coord(c)],
        max(
            EDGE_DB1[encode_edge_coord(e1)],
            EDGE_DB2[encode_edge_coord(e2)]
        )
    );
}

int expheuristic(const CornerCoord& c, const EdgeCoord& e1, const EdgeCoord& e2)
{
    int h3 = EDGE_DB1[encode_edge_coord(e1)] + EDGE_DB2[encode_edge_coord(e2)] + CORNER_DB[encode_corner_coord(c)];
    return h3;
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

bool solvedCoords(const CornerCoord& corner, const EdgeCoord& edge1, const EdgeCoord& edge2)
{
    return  corner.orient == 0 &&
            corner.perm == 0 && 
             
            edge1.comb == 0 && 
            edge1.orient == 0 && 
            edge1.perm == 0 && 
             
            edge2.comb == 923 && 
            edge2.orient == 0 &&
            edge2.perm == 0;
}

IDAResult ida_search(const CornerCoord& corner, const EdgeCoord& edge1, const EdgeCoord& edge2, int g, int bound, vector<int>& path, int last_move, long long& nodes)
{
    nodes++;
    if(solvedCoords(corner,edge1,edge2)) return {true, 0};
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

        EdgeCoord nextEdge1;
        nextEdge1.comb = EDGE_COMB_PERM_NEXT[edge1.comb][edge1.perm][i].comb;
        nextEdge1.perm = EDGE_COMB_PERM_NEXT[edge1.comb][edge1.perm][i].perm;
        nextEdge1.orient = EDGE_ORIENT_NEXT[edge1.comb][edge1.orient][i];

        EdgeCoord nextEdge2;
        nextEdge2.comb = EDGE_COMB_PERM_NEXT[edge2.comb][edge2.perm][i].comb;
        nextEdge2.perm = EDGE_COMB_PERM_NEXT[edge2.comb][edge2.perm][i].perm;
        nextEdge2.orient = EDGE_ORIENT_NEXT[edge2.comb][edge2.orient][i];

        int h = heuristic(nextCorner, nextEdge1, nextEdge2);
        int childF = g + 1 + h;
        int childFex = g+1+expheuristic(nextCorner, nextEdge1, nextEdge2);

        if(childF > bound)
        {
            min_exceeded = min(min_exceeded, childF);
            continue;
        }

        int pos = childCount;

        while(pos > 0 && children[pos - 1].f > childFex)
        {
            children[pos] = children[pos - 1];
            pos--;
        }

        children[pos] =
        {
            i, childFex, nextCorner, nextEdge1, nextEdge2
        };

        childCount++;
    }

    for(int j = 0; j < childCount; ++j)
    {
        const Child& child = children[j];

        path.push_back(child.move);

        auto [found, exceeded] = ida_search(child.corner, child.edge1, child.edge2, g + 1, bound, path, child.move, nodes);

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

    EdgeState e1 = extract_edge_state1(start);
    EdgeCoord startEdge1;
    startEdge1.comb = encode_edge_combination(e1);
    startEdge1.perm = encode_edge_perm(e1);
    startEdge1.orient = encode_edge_orient(e1);

    EdgeState e2 = extract_edge_state2(start);
    EdgeCoord startEdge2;
    startEdge2.comb = encode_edge_combination(e2);
    startEdge2.perm = encode_edge_perm(e2);
    startEdge2.orient = encode_edge_orient(e2);

    int bound = heuristic(startCorner, startEdge1, startEdge2);
    vector<int> path;
    long long nodes = 0;

    while(true)
    {
        cout << "Trying bound: " << bound << "\n";
        path.clear();
        
        auto [found, next_bound] = ida_search(startCorner, startEdge1, startEdge2, 0, bound, path, -1, nodes);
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