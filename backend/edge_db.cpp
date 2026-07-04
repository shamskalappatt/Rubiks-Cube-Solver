#include "edge_db.h"

const int EDGE_STICKERS[12][2] = 
{
    {7,19},
    {5,10},
    {1,52},
    {3,37},
    {23,12},
    {21,41},
    {50,14},
    {48,39},
    {28,25},
    {32,16},
    {34,46},
    {30,43}
};

const int EDGE_SOLVED[12][2] =
{
    {0,2},
    {0,1},
    {0,5},
    {0,4},
    {2,1},
    {2,4},
    {5,1},
    {5,4},
    {3,2},  
    {3,1},
    {3,5},
    {3,4}
};

int8_t EDGE_PIECE_LOOKUP[6][6];

void init_edge_lookup()
{
    for(int a = 0; a<6; ++a)
        for(int b = 0; b<6; ++b)
            EDGE_PIECE_LOOKUP[a][b] = -1;
    
    for(int piece = 0; piece < 12; ++ piece)
    {
        int s0 = EDGE_SOLVED[piece][0];
        int s1 = EDGE_SOLVED[piece][1];

        EDGE_PIECE_LOOKUP[s0][s1] = piece;
        EDGE_PIECE_LOOKUP[s1][s0] = piece;
    }
}

EdgeState extract_edge_state1(const State &s)
{
    EdgeState e;
    for(int i = 0; i<12; ++i)
    {
        e.pos[i] = 255;
        e.orient[i] = 0;
    }

    for(int i = 0; i<12; ++i)
    {
        int e0 = s[EDGE_STICKERS[i][0]];
        int e1 = s[EDGE_STICKERS[i][1]];

        auto piece = EDGE_PIECE_LOOKUP[e0][e1];

        if(piece >= 6) continue;

        e.pos[i] = piece;

        int face = EDGE_SOLVED[piece][0];
        if(e0 == face)
            e.orient[i] = 0;
        else 
            e.orient[i] = 1;
    }
    return e;
}

EdgeState extract_edge_state2(const State& s)
{
    EdgeState e;

    for(int i = 0; i < 12; ++i)
    {
        e.pos[i] = 255;
        e.orient[i] = 0;
    }

    for(int i = 0; i < 12; ++i)
    {
        int e0 = s[EDGE_STICKERS[i][0]];
        int e1 = s[EDGE_STICKERS[i][1]];

        int piece = EDGE_PIECE_LOOKUP[e0][e1];

        if(piece < 6)
            continue;

        int face = EDGE_SOLVED[piece][0];

        e.pos[i] = piece - 6;

        if(e0 == face)
            e.orient[i] = 0;
        else
            e.orient[i] = 1;
    }

    return e;
}

int COMB[13][13];
void build_comb_table()
{
    for(int n = 0; n<13; ++n)
    {
        COMB[n][0] = 1;
        COMB[n][n] = 1;

        for(int r = 1; r<n; ++r)
            COMB[n][r] = COMB[n-1][r-1] + COMB[n-1][r];
    }
}

int encode_edge_combination(const EdgeState& e)
{
    bool occupied[12] = {};

    for(int i = 0; i<12; ++i)
    {
        if(e.pos[i] != 255)
            occupied[i] = true;
    }

    int rank = 0;
    int r = 6;

    for(int slot = 11; slot >= 0; --slot)
    {
        if(occupied[slot])
        {
            rank += COMB[slot][r];
            r--;
        }
    }
    return rank;
}

void decode_edge_combination(int rank, uint8_t occupiedSlots[6])
{
    bool occupied[12] = {};
    int r = 6;

    for(int s = 11; s >= 0; --s)
    {
        if(r == 0)
            break;
        
        if(COMB[s][r] <= rank)
        {
            occupied[s] = true;
            rank -= COMB[s][r];
            r--;
        }
    }

    int i = 0;
    for(int s = 0; s<12; ++s)
    {
        if(occupied[s])
            occupiedSlots[i++] = s;
    }
}

int encode_edge_perm(const EdgeState& e)
{
    int perm[6];

    int idx = 0;
    for(int slot = 0; slot<12; ++slot)
    {
        if(e.pos[slot] != 255)
            perm[idx++] = e.pos[slot];
    }

    bool used[6] = {};

    int rank = 0;
    int fact = 120;
    for(int i = 0; i<5; ++i)
    {
        int count = 0;

        for(int j = 0; j<perm[i]; ++j)
            if(!used[j])
                count++;
            
        used[perm[i]] = true;
        rank += count*fact;

        fact /= (5-i);
    }
    return rank;
}

void decode_edge_perm(int perm_idx, uint8_t perm[6])
{
    bool used[6] = {};
    int fact = 120;  

    for(int i = 0; i<5; ++i)
    {
        int digit = perm_idx/fact;
        perm_idx %= fact;

        int count = -1;
        for(int j = 0; j < 6; ++j)
        {
            if(!used[j])
                count++;

            if(count == digit)
            {
                perm[i] = j;
                used[j] = true;
                break;
            }
        }

        fact /= (5-i);
    }

    for(int j = 0; j<6; ++j)
    {
        if(!used[j])
        {
            perm[5] = j;
            break;
        }
    }
}

int encode_edge_orient(const EdgeState& e)
{
    int idx = 0;
    int cnt = 0;

    for(int slot = 0; slot < 12 && cnt < 6; ++slot)
    {
        if(e.pos[slot] == 255)
            continue;

        idx = idx * 2 + e.orient[slot];
        cnt++;
    }

    return idx;
}

void decode_edge_orient(int idx, uint8_t orient[6])
{
    for(int i = 5; i >= 0; --i)
    {
        orient[i] = idx & 1;
        idx >>= 1;
    }
}

EdgeMove EDGEMOVES[18];

void build_edge_moves()
{
    for(int mv = 0; mv < 18; ++mv)
    {
        State nextState = apply_move(solved, ALL_MOVES[mv].move);

        for(int slot = 0; slot < 12; ++slot)
        {
            int c0 = nextState[EDGE_STICKERS[slot][0]];
            int c1 = nextState[EDGE_STICKERS[slot][1]];

            auto piece = EDGE_PIECE_LOOKUP[c0][c1];

            EDGEMOVES[mv].changePos[slot] = piece;
        }
    }
}

EdgeState apply_edge_move(const EdgeState& cur, int mv)
{
    EdgeState next;

    const EdgeMove& em = EDGEMOVES[mv];

    for(int slot = 0; slot < 12; ++slot)
    {
        next.pos[slot] = cur.pos[em.changePos[slot]];

        if(next.pos[slot] == 255)
            next.orient[slot] = 0;
        else
        {
            if(em.changePos[slot] == slot || mv/6 != 1 || mv%3 == 2)
                next.orient[slot] = cur.orient[em.changePos[slot]];
            else
                next.orient[slot] = !(bool)cur.orient[em.changePos[slot]];
        }
    }
    return next;
}

CombPermNext EDGE_COMB_PERM_NEXT[924][720][18];
uint8_t EDGE_ORIENT_NEXT[924][64][18];

void build_edge_comb_perm_table()
{
    EdgeState cur;

    for(int comb = 0; comb < 924; ++comb)
    {
        uint8_t slots[6];
        decode_edge_combination(comb, slots);

        for(int perm = 0; perm < 720; ++perm)
        {
            for(int i = 0; i < 12; ++i)
            {
                cur.pos[i] = 255;
                cur.orient[i] = 0;
            }

            uint8_t pieces[6];
            decode_edge_perm(perm, pieces);

            for(int i = 0; i < 6; ++i)
                cur.pos[slots[i]] = pieces[i];

            for(int mv = 0; mv < 18; ++mv)
            {
                EdgeState next = apply_edge_move(cur, mv);

                EDGE_COMB_PERM_NEXT[comb][perm][mv].comb =
                    encode_edge_combination(next);

                EDGE_COMB_PERM_NEXT[comb][perm][mv].perm =
                    encode_edge_perm(next);
            }
        }
    }
}

void build_edge_orient_table()
{
    for(int comb = 0; comb < 924; ++comb)
    {
        uint8_t occupiedSlots[6] = {};
        decode_edge_combination(comb, occupiedSlots);
        for(int orient = 0; orient < 64; ++orient)
        {
            EdgeState curr;

            for(int i = 0; i < 12; ++i)
            {
                curr.pos[i] = 255;
                curr.orient[i] = 0;
            }

            uint8_t flips[6];
            decode_edge_orient(orient, flips);
            for(int i = 0; i<6; ++i)
            {
                int slot = occupiedSlots[i];
                curr.pos[slot] = i;
                curr.orient[slot] = flips[i];
            }

            for(int mv = 0; mv<18; ++mv)
            {
                EdgeState next = apply_edge_move(curr,mv);
                EDGE_ORIENT_NEXT[comb][orient][mv] = encode_edge_orient(next);
            }
        }
    }
}

int encode_edge_coord(const EdgeCoord& e)
{
    return (e.comb * 720 + e.perm) * 64 + e.orient;
}

vector<int8_t> build_edge_db1()
{
    const int DB_SIZE = 924 * 720 * 64;

    vector<int8_t> db(DB_SIZE, -1);
    vector<int8_t> prevTracker(DB_SIZE, -1);

    EdgeState solvedState = extract_edge_state1(solved);

    EdgeCoord solvedCoord;
    solvedCoord.comb = encode_edge_combination(solvedState);
    solvedCoord.perm = encode_edge_perm(solvedState);
    solvedCoord.orient = encode_edge_orient(solvedState);

    db[encode_edge_coord(solvedCoord)] = 0;

    int count = 1;

    vector<EdgeCoord> currentLevel = { solvedCoord };

    for(int depth = 0; !currentLevel.empty(); ++depth)
    {
        cout << "Depth " << depth
             << ", states: "
             << currentLevel.size()
             << '\n';

        vector<EdgeCoord> nextLevel;

        for(const EdgeCoord& curr : currentLevel)
        {
            for(int mv = 0; mv < 18; ++mv)
            {
                EdgeCoord next;

                auto cp = EDGE_COMB_PERM_NEXT[curr.comb][curr.perm][mv];

                next.comb = cp.comb;
                next.perm = cp.perm;

                next.orient = EDGE_ORIENT_NEXT[curr.comb][curr.orient][mv];

                int idx = encode_edge_coord(next);

                if(db[idx] != -1)
                    continue;

                db[idx] = depth + 1;
                prevTracker[idx] = mv;
                nextLevel.push_back(next);
                count++;
            }
        }

        currentLevel = move(nextLevel);
    }

    cout << "Built " << count << " states.\n";

    return db;
}

vector<int8_t> build_edge_db2()
{
    const int DB_SIZE = 924 * 720 * 64;

    vector<int8_t> db(DB_SIZE, -1);

    EdgeState solvedState = extract_edge_state2(solved);
    cout << "EXTRACT OK";
    EdgeCoord solvedCoord;
    solvedCoord.comb = encode_edge_combination(solvedState);
    solvedCoord.perm = encode_edge_perm(solvedState);
    solvedCoord.orient = encode_edge_orient(solvedState);

    db[encode_edge_coord(solvedCoord)] = 0;

    int count = 1;

    vector<EdgeCoord> currentLevel = { solvedCoord };

    for(int depth = 0; !currentLevel.empty(); ++depth)
    {
        cout << "Depth " << depth
             << ", states: "
             << currentLevel.size()
             << '\n';

        vector<EdgeCoord> nextLevel;

        for(const EdgeCoord& curr : currentLevel)
        {
            for(int mv = 0; mv < 18; ++mv)
            {
                EdgeCoord next;

                auto cp = EDGE_COMB_PERM_NEXT[curr.comb][curr.perm][mv];

                next.comb = cp.comb;
                next.perm = cp.perm;

                next.orient = EDGE_ORIENT_NEXT[curr.comb][curr.orient][mv];

                int idx = encode_edge_coord(next);

                if(db[idx] != -1)
                    continue;

                db[idx] = depth + 1;
                nextLevel.push_back(next);
                count++;
            }
        }

        currentLevel = move(nextLevel);
    }

    cout << "Built " << count << " states.\n";

    return db;
}

vector<int8_t> EDGE_DB1;
vector<int8_t> EDGE_DB2;

void init_edge_db1()
{
    if(load_db(EDGE_DB1, "edge1.db"))
    {
        cout << "Loaded edge DB 1 from file.\n";
        return;
    }

    cout << "Building edge DB 1 (first time only)...\n";

    EDGE_DB1 = build_edge_db1();

    if(save_db(EDGE_DB1, "edge1.db"))
        cout << "Saved edge1.db\n";
}

void init_edge_db2()
{
    if(load_db(EDGE_DB2, "edge2.db"))
    {
        cout << "Loaded edge DB 2 from file.\n";
        return;
    }

    cout << "Building edge DB 2 (first time only)...\n";

    EDGE_DB2 = build_edge_db2();

    if(save_db(EDGE_DB2, "edge2.db"))
        cout << "Saved edge2.db\n";
}