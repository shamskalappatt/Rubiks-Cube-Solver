#pragma once

#include<array>
#include<string>
#include<vector>
#include<iostream>
#include<cassert>
#include<random>


using namespace std;
using State = array<uint8_t, 54>;
using Move = array<uint8_t, 54>;

Move identity();
extern const State solved;

State apply_move(const State& s, const Move& m);
Move compose(const Move& a, const Move& b);
Move inv(const Move& m);
Move make_move(initializer_list<vector<int>> cycles);

struct MoveTable
{
    Move move;
    string name;
};

extern const vector<MoveTable> ALL_MOVES;

bool is_solved(const State& s);

inline constexpr char FACE_CHARS[] = "URFDLB";

void print_state(const State& s);
vector<int> scramble(State& s, int n = 20);