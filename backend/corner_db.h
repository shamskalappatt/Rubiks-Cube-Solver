#pragma once

#include "DButils.h"
#include "cube.h"

extern const int CORNER_STICKERS[8][3];
extern const int CORNER_SOLVED[8][3];
extern int8_t CORNER_PIECE_LOOKUP[6][6][6];

struct CornerState
{
    uint8_t pos[8];
    uint8_t orient[8];
};

struct CornerMove
{
    uint8_t changePos[8];
};

extern CornerMove CORNERMOVES[18];
void init_corner_lookup();

CornerState extract_corner_state(const State& s);
void build_corner_moves();

extern uint8_t CORNER_ORIENT_TRANS[3][3];
void init_corner_orient_trans();


CornerState apply_corner_move(const CornerState& cur, int mv);


extern uint16_t PERM_NEXT[40320][18];
extern uint16_t ORIENT_NEXT[6561][18];

int encode_corner_perm(const CornerState& c);
void decode_corner_perm(int perm_idx, uint8_t pos[8]);

int encode_corner_orient(const CornerState& c);
void decode_corner_orient(int idx, uint8_t orient[8]);

int encode_corner_state(const CornerState& c);

void build_perm_table();
void build_orient_table();

bool save_db(const vector<int8_t>& db, const string& filename);
bool load_db(vector<int8_t>& db, const string& filename);

struct CornerCoord
{
    uint16_t perm;
    uint16_t orient;
};

int encode_corner_coord(const CornerCoord& c);

vector<int8_t> build_corner_db();

extern vector<int8_t> CORNER_DB;
void init_corner_db();