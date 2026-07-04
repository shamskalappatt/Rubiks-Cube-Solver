#pragma once

#include "cube.h"
#include "DButils.h"

extern const int EDGE_STICKERS[12][2];
extern const int EDGE_SOLVED[12][2];

extern int8_t EDGE_PIECE_LOOKUP[6][6];
void init_edge_lookup();

struct EdgeState
{
    uint8_t pos[12];
    bool orient[12];
};

EdgeState extract_edge_state1(const State& s);
EdgeState extract_edge_state2(const State& s);

extern int COMB[13][13];
void build_comb_table();
int encode_edge_combination(const EdgeState& e);
void decode_edge_combination(int rank, uint8_t slot[6]);

int encode_edge_perm(const EdgeState& e);
void decode_edge_perm(int perm_idx, uint8_t perm[6]);

int encode_edge_orient(const EdgeState& e);
void decode_edge_orient(int idx, uint8_t orient[6]);

struct EdgeMove
{
    uint8_t changePos[12];
};
extern EdgeMove EDGEMOVES[18];
void build_edge_moves();
EdgeState apply_edge_move(const EdgeState& cur, int mv);

struct CombPermNext
{
    uint16_t comb;
    uint16_t perm;
};

extern CombPermNext EDGE_COMB_PERM_NEXT[924][720][18];
extern uint8_t EDGE_ORIENT_NEXT[924][64][18];

void build_edge_comb_perm_table();
void build_edge_orient_table();

struct EdgeCoord
{
    uint16_t comb;
    uint16_t perm;
    uint8_t orient;
};

int encode_edge_coord(const EdgeCoord& e);

vector<int8_t> build_edge_db1();
vector<int8_t> build_edge_db2();
extern vector<int8_t> EDGE_DB1;
extern vector<int8_t> EDGE_DB2;
void init_edge_db1();
void init_edge_db2();