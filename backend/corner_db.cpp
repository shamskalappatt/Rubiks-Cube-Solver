#include "corner_db.h"

const int CORNER_STICKERS[8][3] =
{
    {8,9,20},
    {6,38,18},
    {0,36,51},
    {2,11,53},
    {29,15,26},
    {27,44,24},
    {33,42,45},
    {35,17,47},
};

const int CORNER_SOLVED[8][3]
{
    {0,1,2},
    {0,4,2},
    {0,4,5},
    {0,1,5},
    {3,1,2},
    {3,4,2},
    {3,4,5},
    {3,1,5}
};

int8_t CORNER_PIECE_LOOKUP[6][6][6];

CornerMove CORNERMOVES[18];

uint16_t PERM_NEXT[40320][18];
uint16_t ORIENT_NEXT[6561][18];

vector<int8_t> CORNER_DB;

void init_corner_lookup()
{
    for(int a = 0; a<6; ++a)
        for(int b = 0; b<6; ++b)
            for(int c = 0; c<6; ++c)
                CORNER_PIECE_LOOKUP[a][b][c] = -1;

    for(int piece = 0; piece < 8; ++piece)
    {
        int s0 = CORNER_SOLVED[piece][0];
        int s1 = CORNER_SOLVED[piece][1];
        int s2 = CORNER_SOLVED[piece][2];

        CORNER_PIECE_LOOKUP[s0][s1][s2] = piece;
        CORNER_PIECE_LOOKUP[s0][s2][s1] = piece;
        CORNER_PIECE_LOOKUP[s1][s2][s0] = piece;
        CORNER_PIECE_LOOKUP[s1][s0][s2] = piece;
        CORNER_PIECE_LOOKUP[s2][s1][s0] = piece;
        CORNER_PIECE_LOOKUP[s2][s0][s1] = piece; 
    }
}

CornerState extract_corner_state(const State& s)
{
    CornerState c;
    for(int slot = 0; slot < 8; ++slot)
    {
        int c0 = s[CORNER_STICKERS[slot][0]];
        int c1 = s[CORNER_STICKERS[slot][1]];
        int c2 = s[CORNER_STICKERS[slot][2]];
        auto piece = CORNER_PIECE_LOOKUP[c0][c1][c2];

        int ud = CORNER_SOLVED[piece][0];
        if(c0 == ud)
            c.orient[slot] = 0;
        else if(c1 == ud)
            c.orient[slot] = 1;
        else
            c.orient[slot] = 2;

        c.pos[slot] = piece;
    }
    return c;
}

void build_corner_moves()
{
    CornerState before = extract_corner_state(solved);

    for(int mv = 0; mv < 18; ++mv)
    {
        State nextState = apply_move(solved, ALL_MOVES[mv].move);
        CornerState after = extract_corner_state(nextState);

        for(int slot = 0; slot < 8; ++slot)
        {
            CORNERMOVES[mv].changePos[slot] = after.pos[slot];
        }
    }
}

uint8_t CORNER_ORIENT_TRANS[3][3];
void init_corner_orient_trans()
{
    CORNER_ORIENT_TRANS[0][0] = 0;
    CORNER_ORIENT_TRANS[0][1] = 1;
    CORNER_ORIENT_TRANS[0][2] = 2;

    CORNER_ORIENT_TRANS[1][0] = 2;
    CORNER_ORIENT_TRANS[1][1] = 0;
    CORNER_ORIENT_TRANS[1][2] = 1;

    CORNER_ORIENT_TRANS[2][0] = 1;
    CORNER_ORIENT_TRANS[2][1] = 2;
    CORNER_ORIENT_TRANS[2][2] = 0;
}

CornerState apply_corner_move(const CornerState& cur, int mv)
{
    CornerState next;
    const CornerMove &cm = CORNERMOVES[mv];

    for(int i = 0; i < 8; ++i)
    {
        next.pos[i] = cur.pos[cm.changePos[i]];
        if(cm.changePos[i] == i || mv%3 == 2)
            next.orient[i] = cur.orient[cm.changePos[i]];
        else
            next.orient[i] = CORNER_ORIENT_TRANS[(int)cur.orient[cm.changePos[i]]][mv/6];
    }
    return next;
}


int encode_corner_perm(const CornerState& c)
{
    bool used[8] = {};
    int perm_idx = 0;
    int fact = 5040;
    for(int i = 0; i<7; ++i)
    {
        int count = 0;
        for(int j = 0; j<c.pos[i]; ++j)
            if(!used[j]) count++;
        used[c.pos[i]] = true;
            perm_idx += count*fact;
        fact /= (7-i);
    }
    return perm_idx;
}

void decode_corner_perm(int perm_idx, uint8_t pos[8])
{
    bool used[8] = {};
    int fact = 5040;
    for(int i = 0; i<7; ++i)
    {
        int digit = perm_idx/fact;
        perm_idx %= fact;
        
        int count = -1;
        for(int j = 0; j<8; ++j)
        {
            if(!used[j])
                count++;
            
            if(count == digit)
            {
                pos[i] = j;
                used[j] = true;
                break;
            }
        }
        fact /= (7-i);
    }

    for(int j = 0; j<8; ++j)
    {
        if(!used[j])
        {
            pos[7] = j;
            break;
        }
    }
}

int encode_corner_orient(const CornerState& c)
{
    int idx = 0;

    for(int i = 0; i < 8; i++)
        idx = idx * 3 + c.orient[i];

    return idx;
}

void decode_corner_orient(int idx, uint8_t orient[8])
{
    for(int i = 7; i >= 0; i--)
    {
        orient[i] = idx % 3;
        idx /= 3;
    }
}

int encode_corner_state(const CornerState& c)
{
    return encode_corner_perm(c)*6561 + encode_corner_orient(c);
}

void build_perm_table()
{
    CornerState curr;

    for(int i = 0; i<40320; ++i)
    {
        decode_corner_perm(i, curr.pos);
        for(int j = 0; j<8; ++j)
            curr.orient[j] = 0;
        
        for(int mv = 0; mv < 18; ++mv)
        {
            CornerState next = apply_corner_move(curr, mv);
            PERM_NEXT[i][mv] = encode_corner_perm(next);
        }
    }
}

void build_orient_table()
{
    CornerState curr;

    for(int i = 0; i < 8; ++i)
        curr.pos[i] = i;

    for(int ori = 0; ori < 6561; ++ori)
    {
        decode_corner_orient(ori, curr.orient);

        for(int mv = 0; mv < 18; ++mv)
        {
            CornerState next = apply_corner_move(curr, mv);
            ORIENT_NEXT[ori][mv] = encode_corner_orient(next);
        }
    }
}

int encode_corner_coord(const CornerCoord& c)
{
    return c.perm*6561 + c.orient;
}

vector<int8_t> build_corner_db()
{
    const int DB_SIZE = 40320 * 6561;
    vector<int8_t> db(DB_SIZE, -1);

    CornerState solvedState = extract_corner_state(solved);
    CornerCoord solvedCorners;
    solvedCorners.perm = encode_corner_perm(solvedState);
    solvedCorners.orient = encode_corner_orient(solvedState);

    db[encode_corner_coord(solvedCorners)] = 0;

    int count = 1;
    vector<CornerCoord> currentLevel = {solvedCorners};
    
    for(int depth = 0; !currentLevel.empty(); ++depth)
    {
        cout << "Depth:" << depth << ", states: " << currentLevel.size() << "\n";
        
        vector<CornerCoord> next_level;
        for(const CornerCoord& curr : currentLevel)
        {
            for(int mv = 0; mv<18; ++mv)
            {
                CornerCoord next;
                next.perm = PERM_NEXT[curr.perm][mv];
                next.orient = ORIENT_NEXT[curr.orient][mv];
                int idx = encode_corner_coord(next);

                if(db[idx] != -1)
                    continue;
                
                db[idx] = depth+1;
                next_level.push_back(next);
                count++;
            }
        }
        currentLevel = move(next_level);
    }
    cout << "Built: " << count << " states.\n";
    return db;
}

void init_corner_db()
{
    if(load_db(CORNER_DB, "corner.db"))
    {
        cout << "Loaded corner DB from file.\n";
        return;
    }
    cout << "Building corner DB (first time only, ~1-2 min)...\n" << flush;
    CORNER_DB = build_corner_db();
    if(save_db(CORNER_DB, "corner.db"))
        cout << "Saved to corner.db\n";
    else
        cout << "Warning: could not save corner.db\n";
}